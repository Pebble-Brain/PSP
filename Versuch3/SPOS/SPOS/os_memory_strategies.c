/*! \file
 *  \brief Memory allocation module for the OS.
 *
 * Memory strategies used by the malloc function of os_memory to allocate blocks on the memory.
 * The file contains four strategies: -First-Fit -Next-Fit -Best-Fit -Worst-Fit
 *
 *  \author Lehrstuhl Informatik 11 - RWTH Aachen
 */

#include "os_memory_strategies.h"
#include "os_memory.h"

/*!
 *  First-fit strategy
 *
 *  \param heap The heap in which we want to find a free chunk
 *  \param size	The size of the desired free chunk
 *  \return The first address of the found free chunk. Returns 0, if no chunk was found.
 */
MemAddr os_Memory_FirstFit (Heap *heap, size_t size) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr useEnd = useStart + os_getUseSize(heap);

    MemAddr candidate = useStart;
    size_t chunkSize = 0;

    while (candidate < useEnd && chunkSize < size) {
        if (os_getMapEntry(heap,candidate) == 0) {
            chunkSize++;
        } else {
            chunkSize = 0;
        }
        candidate++;
    }

    if (chunkSize < size) return 0; // If no free spaces were found and end has been reached, return 0
    return candidate - size;
}

/*!
 *  First-fit strategy
 *
 *  \param heap The heap in which we want to find a free chunk
 *  \param size	The size of the desired free chunk
 *  \return The first address of the found free chunk. Returns 0, if no chunk was found.
 */
MemAddr os_Memory_NextFit (Heap *heap, size_t size) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr useEnd = useStart + os_getUseSize(heap);

    MemAddr candidate = heap->last + 1; // Start search at next address after last
    size_t chunkSize = 0;

    while (candidate < useEnd && chunkSize < size) {
        if (os_getMapEntry(heap,candidate) == 0) {
            chunkSize++;
        } else {
            chunkSize = 0;
        }
        candidate++;
    }

    // Wrap around to start if nothing has been found
    if (chunkSize < size) {
        candidate = os_Memory_FirstFit(heap, size); 
    }

    // If no free spaces were found and end has been reached, return 0
    if (candidate == 0) return 0; 

    heap->last = candidate; // Update last address upon successful allocation
    return candidate - size;
}

/*!
 *  Best-fit strategy
 *
 *  \param heap The heap in which we want to find a free chunk
 *  \param size	The size of the desired free chunk
 *  \return The first address of the found free chunk. Returns 0, if no chunk was found.
 */
MemAddr os_Memory_BestFit (Heap *heap, size_t size) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr useEnd = useStart + os_getUseSize(heap);

    MemAddr candidate = useStart;
    size_t chunkSize = 0;
    size_t smallestChunk = 0xFFFF;
    MemAddr smallestChunkAddr = NULL;

    while (candidate < useEnd) {
        if (os_getMapEntry(heap,candidate) == 0) {
            chunkSize++;
        } 
        else {
            // If chunk end has been reached, reset size counter. If it is the smallest found, update accordingly.
            if (chunkSize < smallestChunk && chunkSize >= size) {
                smallestChunk = chunkSize; 
                smallestChunkAddr = candidate - chunkSize + 1;
                if (chunkSize == size) return smallestChunkAddr; // Return early if exact match has been found
            } 
            chunkSize = 0;
        }
        candidate++;
    }

    // Check for free chunk at end of heap
    if (chunkSize < smallestChunk && chunkSize >= size) return candidate - chunkSize;

    if (smallestChunkAddr == NULL) return 0; // If no free spaces were found and end has been reached, return 0
    return smallestChunkAddr;
}

/*!
 *  Worst-fit strategy
 *
 *  \param heap The heap in which we want to find a free chunk
 *  \param size	The size of the desired free chunk
 *  \return The first address of the found free chunk. Returns 0, if no chunk was found.
 */
MemAddr os_Memory_WorstFit (Heap *heap, size_t size) {
    MemAddr useStart = os_getUseStart(heap);
    MemAddr useEnd = useStart + os_getUseSize(heap);

    MemAddr candidate = useStart;
    size_t chunkSize = 0;
    size_t largestChunk = 0;
    MemAddr largestChunkAddr = NULL;

    while (candidate < useEnd) {
        if (os_getMapEntry(heap,candidate) == 0) {
            chunkSize++;
        } 
        else {
            // Record chunk if largest so far
            if (chunkSize > largestChunk && chunkSize >= size) {
                largestChunk = chunkSize; 
                largestChunkAddr = candidate - chunkSize + 1;
                if (chunkSize >= heap->sizePayload/2) return largestChunkAddr; // Return early if free chunk is at least half the heap size
            } 
            chunkSize = 0;
        }
        candidate++;
    }

    // Check for free chunk at end of heap
    if (chunkSize > largestChunk && chunkSize >= size) return candidate - chunkSize;

    if (largestChunkAddr == NULL) return 0; // If no free spaces were found and end has been reached, return 0
    return largestChunkAddr;
}