#include "state_machine.h"

#include "adc_reader.h"
#include "battery_algorithm.h"
#include "led_manager.h"
#include "monitor.h"

static BatteryState_t currentState = BATTERY_STATE_NORMAL;
static BatteryState_t previousState = BATTERY_STATE_NORMAL;

static const BatteryProfile_t batteryProfile =
{
    .fullVoltage     = 4200U,
    .normalVoltage   = 3700U,
    .lowVoltage      = 3400U,
    .criticalVoltage = 3200U
};

void StateMachine_Update(void)
{
	BatteryMeasurement_t measurement = ADCReader_GetMeasurement();

	currentState = BatteryAlgorithm_GetState(
	    measurement.batteryVoltage,
	    &batteryProfile
	);

	LEDManager_Update(currentState);

	if(currentState != previousState)
	{
		Monitor_Print(
		    measurement.adcValue,
		    measurement.batteryVoltage,
		    currentState
		);

	    previousState = currentState;
	}

}

const char *BatteryStateToString(const BatteryState_t state)
{
    switch(state)
    {
        case BATTERY_STATE_FULL:
            return "FULL";

        case BATTERY_STATE_NORMAL:
            return "NORMAL";

        case BATTERY_STATE_LOW:
            return "LOW";

        case BATTERY_STATE_CRITICAL:
            return "CRITICAL";

        case BATTERY_STATE_CHARGING:
            return "CHARGING";

        default:
            return "UNKNOWN";
    }
}
