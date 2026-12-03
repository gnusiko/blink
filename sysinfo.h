#ifndef SYSINFO_H
#define SYSINFO_H
//  Причины перезагрузки
typedef enum{   
    RESET_POWER_ON = 0,  // Включение питания
    RESET_EXTERNAL,      // Кнопка Reset
    RESET_BROWN_OUT,     // Просело напряжение
    RESET_WATCHDOG,      // Сторожевой таймер
    RESET_UNKNOWN        // Неизвестная причина
}ResetReason_t;

ResetReason_t Sysinfo_GetResetReason(void);

#endif