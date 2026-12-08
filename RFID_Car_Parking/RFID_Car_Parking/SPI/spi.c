#include <avr/io.h>

void spi_master_init(void)
{
	// Asetetaan SS (PB2), MOSI (PB3) ja SCK (PB5) ulostuloiksi. MISO (PB4) jää sisääntuloksi.
	DDRB |= (1 << DDB2) | (1 << DDB3) | (1 << DDB5);
	DDRB &= ~(1 << DDB4);

	// SS (PB2) ylös oletuksena (ei valittu)
	PORTB |= (1 << PORTB2);

	// Käynnistetään SPI0 Master-tilassa, kellotaajuus F_CPU/16 (1 MHz @ 16 MHz)
	SPCR0 = (1 << SPE0) | (1 << MSTR0) | (1 << SPR00);
}

char spi_master_tranceiver(char data)
{
	SPDR0 = data;
	while (!(SPSR0 & (1 << SPIF0)));
	return SPDR0;
}