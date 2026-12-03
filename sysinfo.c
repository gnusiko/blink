#include "sysinfo.h"
#include <avr/io.h>
#include <avr/wdt.h>

ResetReason_t Sysinfo_GetResetReason(void){
    uint8_t status = MCUCSR;
    MCUCSR = 0;

    if (status & (1 << WDRF)) {
        return RESET_WATCHDOG;
    }
    if (status & (1 << BORF)) {
        return RESET_BROWN_OUT;
    }
    if (status & (1 << EXTRF)) {
        return RESET_EXTERNAL;
    }
    if (status & (1 << PORF)) {
        return RESET_POWER_ON;
    }

    return RESET_UNKNOWN;
}