#ifndef RTC_H
#define RTC_H


#include "stm32f4xx_ll_rtc.h"
#include "stm32f4xx_ll_pwr.h"
#include "stm32f4xx_ll_rcc.h"
#include <stdint.h>

/* Simple time structure */
typedef struct
{
    uint8_t year;    // 0–99 (2000–2099)
    uint8_t month;   // 1–12
    uint8_t day;     // 1–31
    uint8_t hour;    // 0–23
    uint8_t min;     // 0–59
    uint8_t sec;     // 0–59
} rtc_time_t;



void RTC_LL_Init(void);
void RTC_LL_GetTimeDate(rtc_time_t *t);
#endif
