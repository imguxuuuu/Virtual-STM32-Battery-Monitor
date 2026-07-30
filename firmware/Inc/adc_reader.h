#ifndef ADC_READER_H
#define ADC_READER_H

#include <stdint.h>

typedef struct
{
    uint32_t adcValue;
    uint16_t batteryVoltage;
} BatteryMeasurement_t;

BatteryMeasurement_t ADCReader_GetMeasurement(void);

#endif
