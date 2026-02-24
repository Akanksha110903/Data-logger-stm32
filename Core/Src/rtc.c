#include "rtc.h"


/*function to initialize the RTC*/
void RTC_LL_Init(void)
{

    LL_PWR_EnableBkUpAccess();
    LL_RCC_LSI_Enable();
    while (!LL_RCC_LSI_IsReady());
    LL_RCC_SetRTCClockSource(LL_RCC_RTC_CLKSOURCE_LSI);
    LL_RCC_EnableRTC();
    LL_RTC_DisableWriteProtection(RTC);
    LL_RTC_EnableInitMode(RTC);
    while (!LL_RTC_IsActiveFlag_INIT(RTC));
    LL_RTC_SetAsynchPrescaler(RTC, 127);
    LL_RTC_SetSynchPrescaler(RTC, 255);
    LL_RTC_SetHourFormat(RTC, LL_RTC_HOURFORMAT_24HOUR);
    LL_RTC_DisableInitMode(RTC);
    LL_RTC_EnableWriteProtection(RTC);
}



/*function to get the time and date from RTC*/
void RTC_LL_GetTimeDate(rtc_time_t *t)
{
    uint32_t tr = LL_RTC_TIME_Get(RTC);
    uint32_t dr = LL_RTC_DATE_Get(RTC);

    /* Extract BCD values */
    t->hour  = ((tr >> 20) & 0x3) * 10 + ((tr >> 16) & 0xF);
    t->min   = ((tr >> 12) & 0x7) * 10 + ((tr >> 8) & 0xF);
    t->sec   = ((tr >> 4)  & 0x7) * 10 + (tr & 0xF);

    t->year  = ((dr >> 20) & 0xF) * 10 + ((dr >> 16) & 0xF);
    t->month = ((dr >> 12) & 0x1) * 10 + ((dr >> 8) & 0xF);
    t->day   = ((dr >> 4)  & 0x3) * 10 + (dr & 0xF);
}

