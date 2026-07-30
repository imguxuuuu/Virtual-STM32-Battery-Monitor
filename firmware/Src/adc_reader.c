#include "adc_reader.h"
#include "adc.h"

#define ADC_REFERENCE_MV    3300U
#define ADC_MAX_VALUE       4095U

BatteryMeasurement_t ADCReader_GetMeasurement(void)
{
    BatteryMeasurement_t measurement;

    HAL_ADC_Start(&hadc1);

    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);

    measurement.adcValue = HAL_ADC_GetValue(&hadc1);

    HAL_ADC_Stop(&hadc1);

    measurement.batteryVoltage =
        (measurement.adcValue * ADC_REFERENCE_MV) / ADC_MAX_VALUE;

    return measurement;
}
