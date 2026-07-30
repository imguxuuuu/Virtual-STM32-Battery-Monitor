#include "battery_manager.h"
#include "logger.h"

void BatteryManager_Init(void)
{
    Logger_Print(
        "====================================\r\n"
        " " PROJECT_NAME "\r\n"
        " Firmware Version : " FIRMWARE_VERSION "\r\n"
        " System Boot Successful\r\n"
        "====================================\r\n");
}
