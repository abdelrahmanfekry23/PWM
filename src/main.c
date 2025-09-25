/* main.c */
#include "pwm_config.h"
#include "pwm_interface.h"

/* Small busy-wait delay (optional) */
static void small_delay(volatile unsigned int t) { while (t--) { __asm__ volatile ("nop"); } }

int main(void)
{
    /* Desired frequencies per timer (Hz) */
    const unsigned int f_tim1 = 500U;     /* TIM1_CH1 -> PA8  */
    const unsigned int f_tim2 = 1000U;    /* TIM2_CH1 -> PA0  */
    const unsigned int f_tim3 = 2000U;    /* TIM3_CH1 -> PA6  */
    const unsigned int f_tim4 = 5000U;    /* TIM4_CH1 -> PB6  */

    unsigned int arr1=0, arr2=0, arr3=0, arr4=0;

    /* 1) Init timers with different frequencies */
    PWM_TimerInit(TIM1_BASE, f_tim1, &arr1);
    PWM_TimerInit(TIM2_BASE, f_tim2, &arr2);
    PWM_TimerInit(TIM3_BASE, f_tim3, &arr3);
    PWM_TimerInit(TIM4_BASE, f_tim4, &arr4);

    /* 2) Init PWM output pins (AF Push-Pull 50MHz) */
    /* TIM1_CH1 -> PA8 */
    PWM_PinInit(GPIOA_BASE, 8U);
    /* TIM2_CH1 -> PA0 */
    PWM_PinInit(GPIOA_BASE, 0U);
    /* TIM3_CH1 -> PA6 */
    PWM_PinInit(GPIOA_BASE, 6U);
    /* TIM4_CH1 -> PB6 */
    PWM_PinInit(GPIOB_BASE, 6U);

    /* 3) Enable channel 1 on each timer */
    PWM_ChannelEnable(TIM1_BASE, 1);
    PWM_ChannelEnable(TIM2_BASE, 1);
    PWM_ChannelEnable(TIM3_BASE, 1);
    PWM_ChannelEnable(TIM4_BASE, 1);

    /* 4) Set initial duty cycles (percent) */
    PWM_SetDuty(TIM1_BASE, 1, 10U, arr1);   /* 10% @ 500 Hz  */
    PWM_SetDuty(TIM2_BASE, 1, 30U, arr2);   /* 30% @ 1 kHz   */
    PWM_SetDuty(TIM3_BASE, 1, 60U, arr3);   /* 60% @ 2 kHz   */
    PWM_SetDuty(TIM4_BASE, 1, 90U, arr4);   /* 90% @ 5 kHz   */

    /* Optional: animate duties in a loop (demo) */
    unsigned int d = 0;
    while (1) {
        /* simple ramp 0..100..0 on TIM2 only as a demo */
        PWM_SetDuty(TIM2_BASE, 1, d, arr2);
        if (++d > 100U) d = 0U;
        small_delay(50000U);
    }
}
