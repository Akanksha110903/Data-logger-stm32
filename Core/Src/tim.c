#include "tim.h"
#include "stm32f4xx_ll_tim.h"
#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_rcc.h"

void TIM_Init(void)
{
    /* Enable clock for TIM2 */
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM2);

    /* Timer base configuration
       Assume APB1 timer clock = 84 MHz (typical on F407)
       Example: want 1 kHz trigger rate
       Prescaler = 8400-1  -> 10 kHz timer clock
       ARR = 10-1          -> 1 kHz update event
    */
    LL_TIM_SetPrescaler(TIM2, 8400 - 1);
    LL_TIM_SetAutoReload(TIM2, 10 - 1);
    LL_TIM_SetCounterMode(TIM2, LL_TIM_COUNTERMODE_UP);
    LL_TIM_EnableARRPreload(TIM2);

    /* Set TRGO on update event */
    LL_TIM_SetTriggerOutput(TIM2, LL_TIM_TRGO_UPDATE);

    /* Start timer */
    LL_TIM_EnableCounter(TIM2);
}
