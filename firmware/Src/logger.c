#include "logger.h"
#include "usart.h"

#include <stdint.h>
#include <string.h>

void Logger_Init(void)
{
    /* Reserved for future logger configuration */
}

void Logger_Print(const char *message)
{
    if (message == NULL)
    {
        return;
    }

    HAL_UART_Transmit(&huart1,
                      (uint8_t *)message,
                      strlen(message),
                      HAL_MAX_DELAY);
}
