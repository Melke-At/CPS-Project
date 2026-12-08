#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <string.h>

#include "spi/spi.h"
#include "spi/rc522.h"

// rc522.c-tiedoston funktiot
void rc522_init(void);
uint8_t rc522_get_card_uid(uint8_t *uid);

int main(void)
{
	uint8_t luettu_uid[4];
	uint8_t sallittu_uid[4] = {0};
	uint8_t kortti_rekisteroity = 0;

	spi_master_init();
	rc522_init();

	while (1)
	{
		if (rc522_get_card_uid(luettu_uid))
		{
			// VAIHE 1: Ensimmäinen luettu kortti tallennetaan sallituksi käyttäjäksi
			if (!kortti_rekisteroity)
			{
				memcpy(sallittu_uid, luettu_uid, 4);
				kortti_rekisteroity = 1;
				_delay_ms(1500); // Odotetaan hetki, jotta kortti ehditään vetää pois
			}
			// VAIHE 2: Tarkistetaan täsmääkö seuraava kortti tallennettuun
			else if (memcmp(luettu_uid, sallittu_uid, 4) == 0)
			{
				// Tunnistettu sallittu käyttäjä! (Tähän tulee myöhemmin haluamasi toiminto)
				_delay_ms(500);
			}
			else
			{
				// Tuntematon kortti
				_delay_ms(500);
			}
		}
		_delay_ms(100);
	}
}