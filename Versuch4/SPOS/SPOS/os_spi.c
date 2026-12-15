/*! \file
 *  \brief Drivers for AVRs SPI module
 *
 *  Basic functions for setup and use of the SPI module.
 *
 *  \author Lehrstuhl Informatik 11 - RWTH Aachen
 */

#include "os_spi.h"
#include <avr/io.h>

/// @brief Configures relevant I/O registers/pins and initializes the SPI module.
void os_spi_init()
{
	CS_DESELECT
	// Set port B pins 4, 5, 7 as output (CS, MOSI and CLK respectively)
	DDRB |= 0b10110000;
	// Set MISO as input
	DDRB &= ~(1 << 6);
	PORTB |= (1<<6);

	//   cbi(SPCR, DORD); // MSB first
	//   sbi(SPCR, MSTR); // Use SPI in master mode
	//   cbi(SPCR, CPOL); // High voltage level represents 1
	//   cbi(SPCR, CPHA); // Value read on rising edge of CLK
	//   cbi(SPCR, SPR1); // Fastest prescaler (fclk/2)
	//   cbi(SPCR, SPR0);
	//
	//   sbi(SPSR, SPI2X); // Enable double speed
	//
	//   sbi(SPCR, SPE); // Enable SPI
	
	SPCR = 0b01010000;
	SPSR |= (1 << SPI2X);

	// Configure SRAM to read and write byte sequences
	CS_SELECT
	SPDR = WRMR;
	while (!(SPSR & (1 << SPIF)))
	;
	SPDR = BYTE_MODE;
	while (!(SPSR & (1 << SPIF)))
	;
	CS_DESELECT
}

/// @brief Performs a SPI send This method blocks until the data exchange is completed. Additionally, this method returns the byte which is received in exchange during the communication.
/// @param data The byte which is send to the slave
/// @return The byte received from the slave
uint8_t os_spi_send(uint8_t data)
{
  ATOMIC
  {
    SPDR = data;
    while (!(SPSR & (1 << SPIF)))
      ;
  }
  return SPDR;
}

/// @brief Performs a SPI read This method blocks until the exchange is completed.
/// @return The byte received from the slave
uint8_t os_spi_receive(void)
{
  return os_spi_send(0xFF);
}