/*! \file
 *  \brief Drivers for AVRs SPI module
 *
 *  Basic functions for setup and use of the SPI module.
 *
 *  \author Lehrstuhl Informatik 11 - RWTH Aachen
 */

#include "util.h"
#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>

#define WRMR 0x01
#define BYTE_MODE 0

#define READ 0x03
#define WRITE 0x02

#define CS_SELECT PORTB &= ~(1 << 4);
#define CS_DESELECT PORTB |= (1 << 4);

//! Configures relevant I/O registers/pins and initializes the SPI module.
void os_spi_init();

//! Performs a SPI send This method blocks until the data exchange is completed. Additionally, this method returns the byte which is received in exchange during the communication.
uint8_t os_spi_send(uint8_t data);

//! Performs a SPI read This method blocks until the exchange is completed. 
uint8_t os_spi_receive();