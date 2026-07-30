#include "battery_algorithm.h"

BatteryState_t BatteryAlgorithm_GetState(
    uint16_t batteryVoltage,
    const BatteryProfile_t *profile)
{
	if (batteryVoltage >= profile->fullVoltage)
    {
        return BATTERY_STATE_FULL;
    }
    else if (batteryVoltage >= profile->normalVoltage)
    {
        return BATTERY_STATE_NORMAL;
    }
    else if (batteryVoltage >= profile->lowVoltage)
    {
        return BATTERY_STATE_LOW;
    }
    else
    {
        return BATTERY_STATE_CRITICAL;
    }
}
