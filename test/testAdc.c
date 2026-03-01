#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "serial.h"
#include "adc.h"
#include <avr/interrupt.h>

#define ANALOG_IN1 3
#define ANALOG_IN2 0

int count = 0;
AdcSetup adcSetup = {ANALOG_IN1, 0,0};

ISR(ADC_vect){
    count++;
    if(count > 20000){
        count = 0;
        transmitUARTStr("interrupt gen by ADC, reading...\n");
        int value = getAdcVal(adcSetup); 
        char buffer[20] = {'\0'};
        sprintf(buffer, "adc value=%d\n", value);
        transmitUARTStr(buffer);
    }
}

int main(void){
    initUART(9600); 
    initAdc(adcSetup);
    char buffer[100] = {'\0'};
    int value = 0;

    transmitUARTStr("read adc source 1\n");

    value = getAdcVal(adcSetup);
    sprintf(buffer, "adc value=%d\n", value);
    transmitUARTStr(buffer);

    transmitUARTStr("change adc source and read\n");

    changeAdcSource(&adcSetup, ANALOG_IN2);
    value = getAdcVal(adcSetup);
    sprintf(buffer, "adc value=%d\n", value);
    transmitUARTStr(buffer);

    disableAdc();
    adcSetup.enableAutoTrigger = 1;
    initAdc(adcSetup);

    enableAdcInterrupt();
    startConversion();
    sei();

    while(1){
    }

    return 0;
}
