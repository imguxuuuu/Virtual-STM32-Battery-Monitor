#include "monitor.h"
#include "logger.h"
#include <stdio.h>
#include "state_machine.h"

void Monitor_Print(uint32_t adcValue,
                   uint16_t batteryVoltage,
                   BatteryState_t state)
{
    char message[100];

    snprintf(message,
             sizeof(message),
             "ADC:%lu Voltage:%u mV State:%s\r\n",
             adcValue,
             batteryVoltage,
             BatteryStateToString(state));

    Logger_Print(message);
}
