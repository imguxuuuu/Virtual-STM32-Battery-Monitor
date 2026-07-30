#ifndef MONITOR_H
#define MONITOR_H

#include <stdint.h>
#include "state_machine.h"

void Monitor_Print(uint32_t adcValue,
                   uint16_t batteryVoltage,
                   BatteryState_t state);

#endif
