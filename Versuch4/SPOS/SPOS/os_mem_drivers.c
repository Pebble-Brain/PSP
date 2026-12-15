#include "os_mem_drivers.h"
#include "defines.h"
#include "os_scheduler.h"
#include "os_spi.h"
#include "util.h"
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/io.h>

static void initSRAM_internal(void) {};

/*! \brief Reads a single byte from the specified SRAM address.
 *
 *  \param addr 16-bit memory address to read from
 *  \return The byte value stored at the specified address
 */
static MemValue readSRAM_internal (MemAddr addr) {
    return *(MemValue const*)addr; 
    // Casts 16 bit MemAddr into a pointer that points to an 8 bit memory atom
    // This pointer is then dereferenced and returned
    // const qualifier ensures that a read operation cannot be used to write
}

/*! \brief Writes a single byte to the specified SRAM address.
 *
 *  \param addr 16-bit memory address to write to
 *  \param value The byte value to write
 */
static void writeSRAM_internal (MemAddr addr, MemValue value) {
    *(MemValue*)addr = value;
}

/*! \brief Reads a single byte from the specified SRAM address.
 *
 *  \param addr 16-bit memory address to read from
 *  \return The byte value stored at the specified address
 */
static MemValue readSRAM_external (MemAddr addr) {
    MemValue value;
    ATOMIC {
        CS_SELECT
        os_spi_send(READ);
        os_spi_send(0);
        os_spi_send((uint8_t) (addr >> 8));
        os_spi_send((uint8_t) addr);
        value = os_spi_receive();
        CS_DESELECT
    }
    return value;
}

/*! \brief Writes a single byte to the specified SRAM address.
 *
 *  \param addr 16-bit memory address to write to
 *  \param value The byte value to write
 */
static void writeSRAM_external (MemAddr addr, MemValue value) {
    ATOMIC {
        CS_SELECT
		_delay_us(1);
        os_spi_send(WRITE);
        os_spi_send(0);
        os_spi_send((uint8_t) (addr >> 8));
        os_spi_send((uint8_t) addr);
        os_spi_send(value);
        CS_DESELECT
    }
}

/*! \brief Memory driver instance for the internal SRAM.
 *  
 */
MemDriver intSRAM__ = {
    .init = initSRAM_internal,
    .read = readSRAM_internal,
    .write = writeSRAM_internal
};

/*! \brief Memory driver instance for the external SRAM.
 *  
 */
MemDriver extSRAM__ = {
    .init = os_spi_init,
    .read = readSRAM_external,
    .write = writeSRAM_external
};

/*! \brief Initializes all memory devices.
 *
 *  This function calls the init function of each registered memory driver.
 */
void initMemoryDevices() {
    intSRAM->init();
    extSRAM->init();
}