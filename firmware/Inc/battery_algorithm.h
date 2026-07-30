#ifndef BATTERY_ALGORITHM_H
#define BATTERY_ALGORITHM_H

#include <stdint.h>
#include "state_machine.h"

typedef struct
{
    uint16_t fullVoltage;
    uint16_t normalVoltage;
    uint16_t lowVoltage;
    uint16_t criticalVoltage;

} BatteryProfile_t;

BatteryState_t BatteryAlgorithm_GetState(
    uint16_t batteryVoltage,
    const BatteryProfile_t *profile);

#endif
