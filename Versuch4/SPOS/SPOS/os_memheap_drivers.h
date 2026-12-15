/*! \file
 *  \brief Drivers for OS heap management.
 *
 *  Contains management of several logical heaps, each associated with one MemDriver.
 *
 *  \author Lehrstuhl Informatik 11 - RWTH Aachen
 */

#ifndef _OS_MEMHEAP_DRIVERS_H
#define _OS_MEMHEAP_DRIVERS_H

#include "os_mem_drivers.h"
#include <stddef.h>
#include <avr/pgmspace.h>

//! Number of implemented heaps
#define NUM_HEAPS 2

//! Total heap size, rounded down to keep the heap below the process stacks.
#define HEAP_TOTAL_SIZE ((LOWEST_PROCESS_STACK_ADDRESS - (HEAPOFFSET + AVR_SRAM_START))-((LOWEST_PROCESS_STACK_ADDRESS - (HEAPOFFSET + AVR_SRAM_START)))%3)

//! Map area size (1/3 of total, using integer division)
#define HEAP_MAP_SIZE (HEAP_TOTAL_SIZE / 3)

//! Payload area size (remaining 2/3 of total)
#define HEAP_PAYLOAD_SIZE (HEAP_TOTAL_SIZE - HEAP_MAP_SIZE)

//! External heap range uses an exclusive end address and is rounded to a multiple of 3.
#define EXT_HEAP_START 0
#define EXT_HEAP_END 65535
#define EXT_HEAP_TOTAL_SIZE ((EXT_HEAP_END - EXT_HEAP_START)/3)*3
#define EXT_HEAP_MAP_SIZE (EXT_HEAP_TOTAL_SIZE / 3)
#define EXT_HEAP_PAYLOAD_SIZE 2*(EXT_HEAP_MAP_SIZE)

//! All available heap allocation strategies
typedef enum AllocStrategy {
    OS_MEM_FIRST,
    OS_MEM_NEXT,
    OS_MEM_BEST,
    OS_MEM_WORST,
} AllocStrategy;

typedef struct {
    MemAddr start;
    MemAddr end;  // 0 indicates no chunks allocated
} ChunkRange;

//! The structure of a heap driver which consists of a low level memory driver and heap specific information such as start, size etc...
typedef struct Heap {
    MemDriver* driver;
    size_t startMap;
    size_t sizeMap;
    size_t sizePayload;
    AllocStrategy strategy;
    MemAddr last;
    char const* name;
    ChunkRange processRanges[MAX_NUMBER_OF_PROCESSES];
} Heap;

//! Macro to get pointer to the intHeap__ instance
Heap intHeap__;
#define intHeap (&intHeap__)

//! Macro to get pointer to the extHeap__ instance
Heap extHeap__;
#define extHeap (&extHeap__)

//! This function clears the Heapmap of a specific heap.
void os_initHeap (Heap *heap);

//! Initialises all Heaps.
void os_initHeaps ();

//! Needed for Taskmanager interaction.
Heap* os_lookupHeap (uint8_t index);

//! Needed for Taskmanager interaction.
uint8_t os_getHeapListLength (void);

#endif