#ifndef ADC_H
#define ADC_H

#include <stdint.h>

// trigger source
#define ADC_CONV_DONE_FLAG 0

typedef struct {
    uint8_t analogIn;
    uint8_t triggerSource;
    uint8_t enableAutoTrigger;
} AdcSetup;

void initAdc(AdcSetup setup);

int getAdcVal(AdcSetup adcSetup);

void changeAdcSource(AdcSetup* setup, uint8_t newIn);

void disableAdc();

void enableAdc();

void enableAdcInterrupt();

void startConversion();
#endif
