#ifndef SERIAL_H
#define SERIAL_H
#include <stdint.h>

/**Init serial communication setting up baud rate and frame format.
 * format 8bit None parity 1 stop bit is used
 */
void initUART(uint32_t baudRate);

/**
 * Transmit input data through UART
 * This function waits for transmit buffer to be available
 * before writting to transmit buffer
 */
void transmitUART(unsigned char data);

/**
 * Wait for data to be available in receive buffer and return it
 */
unsigned char receiveUARTBlocking();

/**
 * Transmit input string through UART. '\0' indicate end of array
 */
void transmitUARTStr(char string[]);

unsigned char receiveUARTNonBlocking();

/**
 * set UART Rx interrupt
 */
void setUARTRxInterrupt(uint8_t val);

/**
 * set UART Tx interrupt
 */
void setUARTTxInterrupt(uint8_t val);
#endif
