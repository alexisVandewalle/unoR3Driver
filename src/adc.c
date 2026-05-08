#include "adc.h"
#include <avr/io.h>

void initAdc(AdcSetup setup){
    // disable digital input for ANALOG_IN pin
    if(setup.analogIn <= 5){
        DIDR0 |= _BV(setup.analogIn);
    }
    // set ADC clock prescaler (128 to have a clock less than 200kHz)
    ADCSRA = (ADCSRA & (~0x7)) | (7 << ADPS0);
    if(setup.enableAutoTrigger){
        ADCSRA |= _BV(ADATE);
    }
    ADCSRB = (ADCSRB & 0xF0) | (setup.triggerSource);
    // disabling of power reduction bit for ADC
    PRR &= ~_BV(PRADC);
    // select AREF as reference voltage and select input source (ADC<ANALOG_IN>)
    ADMUX = (0 << REFS0) | (setup.analogIn << MUX0);
    // enabling of ADC
    ADCSRA |= _BV(ADEN);
}

int getAdcVal(AdcSetup setup){
    if(!setup.enableAutoTrigger){
        // write logical one to start conversion bit
        ADCSRA |= _BV(ADSC);
        // wait conversion to be finished
        while(ADCSRA & _BV(ADSC));
    }
    // read data register
    int value = ADCL;
    value |= (ADCH << 8);
    return value;
}

void changeAdcSource(AdcSetup* setup, uint8_t newIn){
    // enable digital input for old ANALOG_IN pin
    if(setup->analogIn <= 5){
        DIDR0 &= ~_BV(setup->analogIn);
    }
    setup->analogIn = newIn;
    // disable digital input for ANALOG_IN pin
    if(setup->analogIn <= 5){
        DIDR0 |= _BV(setup->analogIn);
    }
    // select input source
    ADMUX = (ADMUX &0xF0) | (setup->analogIn << MUX0);
}

void disableAdc(){
    // disabling of ADC
    ADCSRA &= ~_BV(ADEN);
}

void enableAdc(){
    // enabling of ADC
    ADCSRA |= _BV(ADEN);
}

void enableAdcInterrupt(){
    ADCSRA |= _BV(ADIE);
}

void startConversion(){
    ADCSRA |= _BV(ADSC);
}
