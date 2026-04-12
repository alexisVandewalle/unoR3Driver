#include "serial.h"
#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#define LED_PIN 5

uint8_t rxChar;
uint8_t txReady;

ISR(USART_RX_vect){
    rxChar = UDR0;
    UDR0 = rxChar;
}

ISR(USART_TX_vect){
    // toogle LED when TX completes
    PORTB ^= _BV(LED_PIN);
}

int main(void){
    initUART(9600);
    DDRB = _BV(LED_PIN); // set built in led as output

    // test UART no interrupt
    transmitUARTStr("\n-->Test UART without interrupt\n");
    transmitUARTStr("\nEnter a character:");
    rxChar = receiveUARTBlocking();
    transmitUARTStr("\nEcho:");
    transmitUART(rxChar);

    // test UART with interrupt
    transmitUARTStr("\n-->Test UART with interrupt\n");
    setUARTRxInterrupt(1);
    setUARTTxInterrupt(1);
    
    rxChar = 0;
    while(1){
        if(rxChar=='t'){
            setUARTTxInterrupt(0);
        }else if(rxChar=='r'){
            setUARTRxInterrupt(0);
        }
    }
    
    return 0;
}
