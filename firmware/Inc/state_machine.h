#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <stdint.h>

typedef enum
{
    BATTERY_STATE_FULL = 0,
    BATTERY_STATE_NORMAL,
    BATTERY_STATE_LOW,
    BATTERY_STATE_CRITICAL,
    BATTERY_STATE_CHARGING
} BatteryState_t;

/* Battery Voltage Thresholds (mV) */
#define BATTERY_FULL_MV        4200U
#define BATTERY_NORMAL_MV      3700U
#define BATTERY_LOW_MV         3400U
#define BATTERY_CRITICAL_MV    3200U

void StateMachine_Update(void);
const char *BatteryStateToString(BatteryState_t state);

#endif
