#include "os_memory.h"
#include "os_core.h"
#include "os_memory_strategies.h"
#include "util.h"

static void adjustChunkRange(Heap *heap, ProcessID processID, MemAddr start, MemAddr end, bool isAdded);


//! Get the size of the heap-map.
size_t os_getMapSize(const Heap *heap) {
    return heap->sizeMap;
}

//!  Get the size of the usable heap.
size_t os_getUseSize(const Heap *heap) {
    return heap->sizePayload;
}

//!  Get the start of the heap-map.
MemAddr os_getMapStart(const Heap *heap) {
    return heap->startMap;
}

//!  Get the start of the usable heap.
MemAddr os_getUseStart(const Heap *heap) {
    return heap->startMap + heap->sizeMap;
}

static MemValue getHighNibble (const Heap *heap, MemAddr addr) {
    return (heap->driver->read(addr) >> 4);
}

static void setHighNibble(const Heap *heap, MemAddr addr, MemValue value) {
    MemValue current = heap->driver->read(addr);
    MemValue updated = (current & 0x0F) | (value << 4);
    heap->driver->write(addr, updated);
}

static MemValue getLowNibble (const Heap *heap, MemAddr addr) {
    return (heap->driver->read(addr) & 0x0F);
}

static void setLowNibble(const Heap *heap, MemAddr addr, MemValue value) {
    MemValue current = heap->driver->read(addr);
    MemValue updated = (current & 0xF0) | (0x0F & value);
    heap->driver->write(addr, updated);
}

/*! \brief Assigns a value in the map corresponding a memory address 
 *
 *  \param heap The heap on whos map the entry is supposed to be set
 *  \param addr	The address in use space for which the corresponding map entry shall be set
 *  \param value The value that is supposed to be set onto the map (valid range: 0x0 - 0xF)
 */
static void setMapEntry(const Heap *heap, MemAddr addr, MemValue value) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr offset = addr - useStart;
    MemAddr mapAddr = os_getMapStart(heap) + (offset / 2);

    if (offset % 2) {
        setLowNibble(heap, mapAddr, value);
    } else {
        setHighNibble(heap, mapAddr, value);
    }
}

/*! \brief This function is used to get a heap map entry on a specific heap
 *
 *  \param heap The heap from whos map the entry is supposed to be fetched
 *  \param addr	The address in use space for which the corresponding map entry shall be fetched
 */
MemValue os_getMapEntry	(const Heap* heap, MemAddr addr) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr offset = addr - useStart;
    MemAddr mapAddr = os_getMapStart(heap) + (offset / 2);

    if (offset % 2) {
        return getLowNibble(heap, mapAddr);
    } else {
        return getHighNibble(heap, mapAddr);
    }      
}

/*! \brief This function is used to determine where a chunk starts if a given address might not point to the start of the chunk but to some place inside of it.
 *
 *  \param heap	The heap the chunk is on hand in
 *  \param addr	The address that points to some byte of the chunk
 */
MemAddr os_getFirstByteOfChunk(const Heap *heap, MemAddr addr) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr useEnd = useStart + os_getUseSize(heap);

    // Check that the payload address is valid and does point to a chunk
    if (addr < useStart || addr >= useEnd) return 0;
    if (os_getMapEntry(heap, addr) == 0x0) return 0;

    // Decrement the address until is no longer a continuation, or reaches the start of the heap
    MemAddr candidate = addr;
    while (candidate > useStart && os_getMapEntry(heap, candidate) == 0xF) candidate--;
    return candidate;
}

/*! \brief Takes a use-pointer and computes the length of the chunk. This only works for occupied chunks. The size of free chunks is always 0.
 *
 *  \param heap	The heap to be used
 *  \param addr	The address that points to some byte of the chunk
 *  \returns The chunk's length.
 */
uint16_t os_getChunkSize(const Heap *heap, MemAddr addr) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr useEnd = useStart + os_getUseSize(heap);

    // Check that the payload address is valid and does point to a chunk
    MemAddr start = os_getFirstByteOfChunk(heap, addr);
    if (start == 0) return 0;

    // Incrementfd the address until is no longer a continuation, or reaches the start of the heap
    MemAddr end = addr + 1;
    while (end < useEnd && os_getMapEntry(heap, end) == 0xF) end++;
    return end - start;
}

/*! \brief This function determines the value of the first nibble of a chunk.
 *
 *  \param heap	The heap to be used
 *  \param addr	The address that points to some byte of the chunk
 *  \returns The map entry that corresponds to the first byte of the chunk
 */
ProcessID getOwnerOfChunk(const Heap* heap, MemAddr addr) {
    MemAddr first = os_getFirstByteOfChunk(heap, addr);
    return os_getMapEntry(heap, first);
}

//!  Changes the memory management strategy.
void os_setAllocationStrategy(Heap *heap, AllocStrategy allocStrat) {
    heap->strategy = allocStrat;
}

//!  Returns the current memory management strategy.
AllocStrategy os_getAllocationStrategy(const Heap *heap) {
    return heap->strategy;
}

/*! \brief Allocates a chunk of memory on the medium given by the driver and reserves it for the current process.
 *  \param heap	The heap to be used
 *  \param size The amount of memory to be allocated in Bytes. Must be able to handle a single byte and values greater than 255.
 *  \returns A pointer to the first Byte of the allocated chunk. 0 if allocation fails (0 is never a valid address).
*/
MemAddr os_malloc (Heap* heap, size_t size) { 
    os_enterCriticalSection();
    ProcessID pid = os_getCurrentProc();
    MemAddr start = 0;

    // Allocation strategy switch statement
    switch (os_getAllocationStrategy(heap)) {
        case OS_MEM_FIRST:
            start = os_Memory_FirstFit(heap, size);
            break;
        case OS_MEM_NEXT:
            start = os_Memory_NextFit(heap, size);
            break;
        case OS_MEM_BEST:
            start = os_Memory_BestFit(heap, size);
            break;
        case OS_MEM_WORST:
            start = os_Memory_WorstFit(heap, size);
            break;
        default:
            break;
    }

    // Catch failure of allocation
    if (start == 0) {
        os_leaveCriticalSection();
		os_errorPStr(PSTR("error: no chunk available"));
        return 0;
    }

    setMapEntry(heap, start, pid); // Mark start of chunk with PID
    for (MemAddr index = start + 1; index < start + size; index++) {
        setMapEntry(heap, index, 0xF); // Set continuation bytes
    }

    adjustChunkRange(heap, pid, start, start+size, ALLOC);

    os_leaveCriticalSection();
    return start;
}

/// @brief Moves a chunk and updates the heap map for its new, larger allocation.
/// @param heap The heap where the Moving takes place
/// @param oldChunk The first Address of the old Chunk that is to be moved
/// @param oldSize The size of the old Chunk
/// @param newChunk The first Address of the new Chunk
/// @param newSize The size of the new Chunk
void moveChunk (Heap* heap, MemAddr oldChunk, size_t oldSize, MemAddr newChunk, size_t newSize){
    ProcessID processID = os_getMapEntry(heap, oldChunk);

    // Copy from front to back when the destination is lower; this avoids
    // overwriting unread bytes. The reverse direction handles the opposite case.
    if (newChunk < oldChunk) {
        for (size_t i = 0; i < oldSize; i++) {
            MemValue curr = heap->driver->read(oldChunk + i);
            heap->driver->write(newChunk + i, curr);
        }
    } else {
        for (size_t i = oldSize; i > 0; i--) {
            MemValue curr = heap->driver->read(oldChunk + i - 1);
            heap->driver->write(newChunk + i - 1, curr);
        }
    }

    // Release every address occupied by the old allocation.
    for (size_t i = 0; i < oldSize; i++) {
        setMapEntry(heap, oldChunk + i, 0);
    }

    // Mark the new allocation and its continuation bytes in the heap map.
    for (size_t i = 0; i < newSize; i++) {
        setMapEntry(heap, newChunk + i, 0xF);
    }

    setMapEntry(heap, newChunk, processID);

    // Adjust chunk information
    adjustChunkRange(heap, processID, oldChunk, oldChunk + oldSize, RELEASE);
    adjustChunkRange(heap, processID, newChunk, newChunk + newSize, ALLOC);
}


/// @brief Performs as realloc should with ownershiptest beforehand.
// 
/// @param heap Heap that the operation is to be performed on
/// @param addr Any address within the allocated chunk
/// @param size Requested new size of chunk
/// @param current Process that wishes to modify chunk
/// @return The starting address after reallocation, or 0 upon failure
MemAddr os_reallocOwnerRestricted(Heap *heap, MemAddr addr, size_t size, ProcessID current){
	os_enterCriticalSection();
	
	// Get needed info
	MemAddr start = os_getFirstByteOfChunk(heap, addr); // Start of chunk
    size_t curSize = os_getChunkSize(heap, start); // Size of chunk before reallocation
    MemAddr end = start + curSize; // End of chunk

    MemAddr payloadStart = os_getUseStart(heap);
    MemAddr payloadEnd = payloadStart + os_getUseSize(heap);
	
	// Ensure correct ownership
	if(os_getMapEntry(heap, start)!=current){
		os_leaveCriticalSection();
		os_errorPStr(PSTR("Processes tried changing unowned chunk"));
		return 0;
    }
	
	// Case 1: shrink
	if(curSize >= size){
		for(size_t i = size; i < curSize; i++){
			setMapEntry(heap, start+i, 0); // Erase map entry for old chunk
		}
        adjustChunkRange(heap, current, start, end, RELEASE);
        adjustChunkRange(heap, current, start, start + size, ALLOC); 
		os_leaveCriticalSection();
		return start;
	}
	
	// Iterate over needed space to grow and check if it is free and within bounds
    size_t increase = size - curSize;
    size_t forwardFree = 0;
    MemAddr next = end;

    while (next < payloadEnd && forwardFree < increase &&
           os_getMapEntry(heap, next) == 0) {
        forwardFree++;
        next++;
    }
	
	// Case 2: grow in place
	if(forwardFree == increase){
		for(size_t i = 0; i < increase; i++){
			setMapEntry(heap,end+i,0xF);
		}
        adjustChunkRange(heap, current, start, start + size, ALLOC);
		os_leaveCriticalSection();
		return start;
	}
	
    // If moving forward, the entire area should be moved forward as far as possible to defragment the memory.
    size_t backwardFree = 0;
    MemAddr previous = start;
    while (previous > payloadStart && os_getMapEntry(heap, previous - 1) == 0) {
        previous--;
        backwardFree++;
    }

    // Case 3: move to a new block considering free space both forwards and backwards
    if (backwardFree + forwardFree >= increase) {
        MemAddr newStart = start - backwardFree;
        moveChunk(heap, start, curSize, newStart, size);
        os_leaveCriticalSection();
        return newStart;
    }

	// Check for a new chunk using the heap's configured allocation strategy
	MemAddr new = 0;
	switch (os_getAllocationStrategy(heap)) {
		case OS_MEM_FIRST:
		new = os_Memory_FirstFit(heap, size);
		break;
		case OS_MEM_NEXT:
		new = os_Memory_NextFit(heap, size);
		break;
		case OS_MEM_BEST:
		new = os_Memory_BestFit(heap, size);
		break;
		case OS_MEM_WORST:
		new = os_Memory_WorstFit(heap, size);
		break;
		default:
		break;
	}
	
	if (new == 0) {
		os_leaveCriticalSection();
		os_errorPStr(PSTR("error: no chunk available"));
		return 0;
	}
	
	// Case 4: Move to the new chunk
	moveChunk(heap, start, curSize, new, size);
	os_leaveCriticalSection();
	return new;
	
}

/// @brief Resizes a chunk owned by the current process.
/// @details Shrinking keeps the chunk at its current address. When growing, free
///          space immediately after the chunk is preferred. If that is
///          insufficient, free space before and after the chunk is combined and
///          the chunk is moved as far toward the beginning of the heap as
///          possible. Only if adjacent free space is insufficient is a new
///          location searched for using the heap's configured allocation
///          strategy. If reallocation fails, the original chunk is unchanged.
/// @param heap The heap on which the reallocation is performed
/// @param addr One adress inside of the chunk that is supposed to be reallocated
/// @param size The size the new chunk is supposed to have
/// @return First adress (in use space) of the newly allocated chunk
MemAddr os_realloc(Heap *heap, MemAddr addr, size_t size) {
	ProcessID current = os_getCurrentProc();
	return os_reallocOwnerRestricted(heap, addr, size, current);
}


/*! \brief Frees a chunk of allocated memory on the medium given by the driver. 
 * This function checks if the call has been made by someone with the right to do it 
 * (i.e. the process that owns the memory or the OS). This function is made 
 * in order to avoid code duplication and is called by several functions that, 
 * in some way, free allocated memory such as os_freeProcessMemory/os_free...
 *  \param heap	The heap to be used
 *  \param addr An address inside of the chunk (not necessarily the start).
 *  \param owner The expected owner of the chunk to be freed
*/
void os_freeOwnerRestricted (Heap* heap, MemAddr addr, ProcessID owner) {
    os_enterCriticalSection();
    MemAddr start = os_getFirstByteOfChunk(heap, addr);

    size_t size = os_getChunkSize(heap, start);
    size_t end = start + size;

    // Verify that the chunk belongs to the process
    if(os_getMapEntry(heap, start) != owner) {
        os_leaveCriticalSection();
		os_errorPStr(PSTR("Processes tried freeing unowned chunk"));
        return;
    }

    for (MemAddr index = start; index < end; index++) {
        setMapEntry(heap, index, 0); // Clear map bytes
    }

    adjustChunkRange(heap, owner, start, end, RELEASE);
    os_leaveCriticalSection();
}

/*! \brief Frees a chunk of allocated memory of the currently running process on the given heap
 *  \param heap	The heap to be used
 *  \param addr An address inside of the chunk (not necessarily the start).
*/
void os_free(Heap* heap, MemAddr addr) {
    ProcessID current = os_getCurrentProc();
    os_freeOwnerRestricted(heap, addr, current);
}

/*! \brief This function realises the garbage collection. When called, every allocated memory chunk of the given process is freed
 *  \param heap	The heap on which we look for allocated memory
 *  \param pid The ProcessID of the process that owns all the memory to be freed
*/
void os_freeProcessMemory (Heap* heap, ProcessID pid) {
    
    // Process 0 (idle) cannot own dynamic memory; 0x0 in the Map means free
    if (pid == 0 || pid >= MAX_NUMBER_OF_PROCESSES) return;

    os_enterCriticalSection();
    MemAddr start = heap->processRanges[pid].start;
    MemAddr end = heap->processRanges[pid].end;

    for(MemAddr candidate = start; candidate < end; candidate++) {
        if (os_getMapEntry(heap, candidate) == pid) { // Find matching PIDs in the map area
            size_t chunkSize = os_getChunkSize(heap, candidate); 
            os_freeOwnerRestricted(heap, candidate, pid); // Clear chunk
            candidate += chunkSize-1; // Advance the search by the chunk size (note outside loop increments by 1)
        }
    }
    
    os_leaveCriticalSection();
}

/// @brief Adjust chunk boundaries when chunks are added or removed
/// @param start The lower address of the chunk
/// @param end The higher address of the chunk
/// @param process The owner of the chunk
/// @param heap The heap whose chunk information is to be modified
/// @param isAdded 0 indicates release, 1 indicates allocation
static void adjustChunkRange (Heap* heap, ProcessID processID, MemAddr start, MemAddr end, bool isAdded) {
    // Get range for current heap and process
    ChunkRange *range = &heap->processRanges[processID];

    // Case 1: allocating first chunk
    if (isAdded && range->end == 0) {
        range->end = end;
        range->start = start;
        return;
    }

    // Case 2: releasing last chunk
    if (!isAdded && range->end == end && range->start == start) {
        range->end = 0;
        return;
    }

    // Cases 3 and 4: expanding boundaries when chunk is added
    if (isAdded) {
        if (start < range->start) {
            range->start = start;
        }
        if (end > range->end) {
            range->end = end;
        }
    } else { // When process is removed
        if (start == range->start) {
            range->start = end; // Conservative boundary
        }
        if (end == range->end) {
            range->end = start;
        }
    }

    return;
}

/// @brief Resets chunk information in all heaps for a given process ID
/// @param processID The process for which chunk information is cleared
void os_resetChunkInformation (ProcessID processID) {
	uint8_t numHeaps = os_getHeapListLength();
	for (uint8_t i = 0; i < numHeaps; i++) {
		os_lookupHeap(i)->processRanges[processID].end = 0;
	}
}