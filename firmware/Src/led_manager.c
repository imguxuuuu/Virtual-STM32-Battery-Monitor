#include "led_manager.h"
#include "gpio.h"
#include <stdint.h>

static uint8_t blinkState = 0;

void LEDManager_Update(BatteryState_t state)
{
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);

	switch(state)
	{
	case BATTERY_STATE_FULL:
	    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
	    break;

	case BATTERY_STATE_NORMAL:
	    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);
	    break;

	case BATTERY_STATE_LOW:
	    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);
	    break;

	case BATTERY_STATE_CRITICAL:

	    blinkState = !blinkState;

	    HAL_GPIO_WritePin(GPIOB,
	                      GPIO_PIN_14,
	                      blinkState ? GPIO_PIN_SET : GPIO_PIN_RESET);

	    break;

	default:
	    break;
	}
}
