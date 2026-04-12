#include <avr/io.h>
#include <util/delay.h>
#define F_OSC ((float)F_CPU)
#include <math.h>
#include "serial.h"
#include <avr/interrupt.h>

void initUART(uint32_t baudRate){
    // disable interrupt
    cli();
    // setting uart as asynchronous
    UCSR0C |= 0 << UMSEL00;
    UCSR0C &= ~_BV(UCPOL0);
    // setting of baud rate
    int ubrrVal = (int) roundf(F_OSC/(16.0f*((float)baudRate))-1.0f);
    UBRR0H = ubrrVal>>8;
    UBRR0L = (ubrrVal & 0xFF);
    // setting of frame format (8N1 8 bits-None parity-1 stop)
    // number of data bits (8 data bits)
    UCSR0B &= ~_BV(UCSZ02);
    UCSR0C |= 3 << UCSZ00;
    // number of stop bits
    UCSR0B &= ~_BV(USBS0);
    // parity check bit (no parity check)
    UCSR0C &= (~_BV(UPM00)) & (~_BV(UPM01));
    // enable receiver or transmitter
    UCSR0B |= _BV(TXEN0);
    UCSR0B |= _BV(RXEN0);
    // enable interrupt
    sei();
}

void transmitUART(unsigned char data){
    /* Wait for empty transmit buffer */
    while (!(UCSR0A & (1<<UDRE0)));
    UDR0 = data;
}

unsigned char receiveUARTBlocking(){
    // wait for a data to be received
    while(!(UCSR0A & _BV(RXC0)));
    unsigned char data = UDR0;
    return data;
}

void transmitUARTStr(char string[]){
    int i=0; 
    while(string[i]!='\0'){
        transmitUART(string[i]); 
        i++;
    }
}

unsigned char receiveUARTNonBlocking(){
    unsigned char data = UDR0;
    return data;
}

void setUARTRxInterrupt(uint8_t val){
    cli();
    UCSR0B &= ~_BV(RXCIE0);
    UCSR0B |= val<<RXCIE0;
    sei();
}

void setUARTTxInterrupt(uint8_t val){
    cli();
    UCSR0B &= ~_BV(TXCIE0);
    UCSR0B |= val<<TXCIE0;
    sei();
}