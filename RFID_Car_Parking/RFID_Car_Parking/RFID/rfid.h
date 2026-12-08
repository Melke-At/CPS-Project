
#ifndef RFID_H_
#define RFID_H_

#include <avr/io.h>
#include <stdint.h>

#define RFID_CS  PB2
#define RFID_RST PB1
#define RFID_IRQ PD2

void SPI_Init(void);
uint8_t SPI_Transfer(uint8_t data);

void RFID_Reset(void);
void RFID_Init(void);

void RFID_Write(uint8_t reg, uint8_t value);
uint8_t RFID_Read(uint8_t reg);

uint8_t RFID_Transceive(
uint8_t *sendData,
uint8_t sendLength,
uint8_t *receiveData,
uint8_t *receiveLength
);

uint8_t RFID_ReadUID(uint8_t *uid);

#endif
