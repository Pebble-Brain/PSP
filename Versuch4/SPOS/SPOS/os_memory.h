/*! \file
 *  \brief Library for OS memory management.
 *
 *  Contains heap management functionality for the OS.
 *
 *  \author Lehrstuhl Informatik 11 - RWTH Aachen
 */

#ifndef _OS_MEMORY_H
#define _OS_MEMORY_H


#define RELEASE 0
#define ALLOC 1

#include "os_mem_drivers.h"
#include "os_memheap_drivers.h"
#include "os_scheduler.h"

//! Function used to allocate private memory.
MemAddr os_malloc(Heap *heap, size_t size);

//! Function used to reallocate private memory.
MemAddr os_realloc(Heap *heap, MemAddr addr, size_t size);

//! Function used by processes to free their own allocated memory
void os_free(Heap *heap, MemAddr addr);

//!  Frees the chunk iff it is owned by the given owner.
void os_freeOwnerRestricted(Heap *heap, MemAddr addr, ProcessID owner);

//!  Function used to get the value of a single map entry, this is made public so the allocation strategies can use it.
MemValue os_getMapEntry(const Heap *heap, MemAddr addr);

//!  Function that realises the garbage collection.
void os_freeProcessMemory(Heap *heap, ProcessID pid);

//! Get the size of the heap-map.
size_t os_getMapSize(const Heap *heap);

//!  Get the size of the usable heap.
size_t os_getUseSize(const Heap *heap);

//!  Get the start of the heap-map.
MemAddr os_getMapStart(const Heap *heap);

//!  Get the start of the usable heap.
MemAddr os_getUseStart(const Heap *heap);

//!  Get the size of a chunk on a given address.
uint16_t os_getChunkSize(const Heap *heap, MemAddr addr);

//!  Get the address of the first byte of chunk.
MemAddr os_getFirstByteOfChunk(const Heap *heap, MemAddr addr);

//! This function determines the value of the first nibble of a chunk.
ProcessID getOwnerOfChunk(const Heap* heap, MemAddr addr);

//! Moves chunk to new location by copying
void moveChunk (Heap* heap, MemAddr oldChunk, size_t oldSize, MemAddr newChunk, size_t newSize);

//!  Changes the memory management strategy.
void os_setAllocationStrategy(Heap *heap, AllocStrategy allocStrat);

//!  Returns the current memory management strategy.
AllocStrategy os_getAllocationStrategy(const Heap *heap);

//! Resets chunk information in all heaps for a given process ID
void os_resetChunkInformation (ProcessID processID);

#endif