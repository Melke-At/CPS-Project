#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "rfid.h"

#define RFID_SS      PB2
#define RFID_RST     PC0

// RC522 registers
#define CommandReg      0x01
#define ComIEnReg       0x02
#define ComIrqReg       0x04
#define ErrorReg        0x06
#define FIFODataReg     0x09
#define FIFOLevelReg    0x0A
#define ControlReg      0x0C
#define BitFramingReg   0x0D
#define ModeReg         0x11
#define TxControlReg    0x14
#define TxASKReg        0x15
#define TModeReg        0x2A
#define TPrescalerReg   0x2B
#define TReloadRegH     0x2C
#define TReloadRegL     0x2D
#define VersionReg      0x37

// RC522 commands
#define PCD_IDLE        0x00
#define PCD_TRANSCEIVE  0x0C
#define PCD_SOFTRESET   0x0F

// Card commands
#define PICC_REQIDL     0x26
#define PICC_ANTICOLL   0x93

static void RFID_Select(void)
{
	PORTB &= ~(1 << RFID_SS);
}

static void RFID_Deselect(void)
{
	PORTB |= (1 << RFID_SS);
}

static void RFID_WriteRegister(uint8_t reg, uint8_t value)
{
	RFID_Select();

	SPI_Transfer((reg << 1) & 0x7E);
	SPI_Transfer(value);

	RFID_Deselect();
}

static uint8_t RFID_ReadRegister(uint8_t reg)
{
	uint8_t value;

	RFID_Select();

	SPI_Transfer(((reg << 1) & 0x7E) | 0x80);
	value = SPI_Transfer(0x00);

	RFID_Deselect();

	return value;
}

static void RFID_SetBitMask(uint8_t reg, uint8_t mask)
{
	RFID_WriteRegister(reg, RFID_ReadRegister(reg) | mask);
}

static uint8_t RFID_Transceive(
uint8_t *sendData,
uint8_t sendLength,
uint8_t *receiveData,
uint8_t *receiveLength)
{
	uint8_t irq;
	uint8_t error;
	uint8_t i;
	uint8_t count;

	RFID_WriteRegister(CommandReg, PCD_IDLE);
	RFID_WriteRegister(ComIrqReg, 0x7F);
	RFID_WriteRegister(FIFOLevelReg, 0x80);

	for (i = 0; i < sendLength; i++)
	{
		RFID_WriteRegister(FIFODataReg, sendData[i]);
	}

	RFID_WriteRegister(CommandReg, PCD_TRANSCEIVE);
	RFID_SetBitMask(BitFramingReg, 0x80);

	// Wait for the RC522 response
	for (i = 0; i < 100; i++)
	{
		irq = RFID_ReadRegister(ComIrqReg);

		if (irq & 0x30)
		break;

		if (irq & 0x01)
		return 0;
	}

	RFID_WriteRegister(BitFramingReg, 0x00);

	if (i == 100)
	return 0;

	error = RFID_ReadRegister(ErrorReg);

	if (error & 0x1B)
	return 0;

	count = RFID_ReadRegister(FIFOLevelReg);

	if (count == 0 || count > 16)
	return 0;

	for (i = 0; i < count; i++)
	{
		receiveData[i] = RFID_ReadRegister(FIFODataReg);
	}

	*receiveLength = count;

	return 1;
}

void RFID_Init(void)
{
	// PC0 is the RC522 reset output
	DDRC |= (1 << RFID_RST);
	PORTC |= (1 << RFID_RST);

	SPI_Init();

	_delay_ms(50);

	// Hardware reset
	PORTC &= ~(1 << RFID_RST);
	_delay_ms(10);
	PORTC |= (1 << RFID_RST);
	_delay_ms(50);

	// Software reset
	RFID_WriteRegister(CommandReg, PCD_SOFTRESET);
	_delay_ms(50);

	// Timer configuration
	RFID_WriteRegister(TModeReg, 0x8D);
	RFID_WriteRegister(TPrescalerReg, 0x3E);
	RFID_WriteRegister(TReloadRegL, 30);
	RFID_WriteRegister(TReloadRegH, 0);

	RFID_WriteRegister(TxASKReg, 0x40);
	RFID_WriteRegister(ModeReg, 0x3D);

	// Enable antenna
	if (!(RFID_ReadRegister(TxControlReg) & 0x03))
	{
		RFID_SetBitMask(TxControlReg, 0x03);
	}
}

uint8_t RFID_GetUID(uint8_t *uid)
{
	uint8_t sendData[2];
	uint8_t receiveData[5];
	uint8_t receiveLength = 0;

	// Request a card
	sendData[0] = PICC_REQIDL;

	RFID_WriteRegister(BitFramingReg, 0x07);

	if (!RFID_Transceive(sendData, 1, receiveData, &receiveLength))
	return 0;

	if (receiveLength != 2)
	return 0;

	// Anticollision command
	sendData[0] = PICC_ANTICOLL;
	sendData[1] = 0x20;

	RFID_WriteRegister(BitFramingReg, 0x00);

	if (!RFID_Transceive(sendData, 2, receiveData, &receiveLength))
	return 0;

	if (receiveLength != 5)
	return 0;

	// Check UID checksum
	if ((uint8_t)(receiveData[0] ^
	receiveData[1] ^
	receiveData[2] ^
	receiveData[3]) != receiveData[4])
	{
		return 0;
	}

	uid[0] = receiveData[0];
	uid[1] = receiveData[1];
	uid[2] = receiveData[2];
	uid[3] = receiveData[3];

	return 1;
}