#include "pwm_config.h"
#include "pwm_interface.h"

int main(void)
{
    unsigned int arr1=0, arr2=0, arr3=0, arr4=0;

    /* Init timers (different frequencies) */
    PWM_TimerInit(TIM1_BASE, 500U,  &arr1);   // TIM1_CH1 -> PA8
    PWM_TimerInit(TIM2_BASE, 1000U, &arr2);   // TIM2_CH1 -> PA0
    PWM_TimerInit(TIM3_BASE, 2000U, &arr3);   // TIM3_CH1 -> PA6
    PWM_TimerInit(TIM4_BASE, 5000U, &arr4);   // TIM4_CH1 -> PB6

    /* Init pins */
    PWM_PinInit(GPIOA_BASE, 8U);  // PA8
    PWM_PinInit(GPIOA_BASE, 0U);  // PA0
    PWM_PinInit(GPIOA_BASE, 6U);  // PA6
    PWM_PinInit(GPIOB_BASE, 6U);  // PB6

    /* Enable channels */
    PWM_ChannelEnable(TIM1_BASE, 1);
    PWM_ChannelEnable(TIM2_BASE, 1);
    PWM_ChannelEnable(TIM3_BASE, 1);
    PWM_ChannelEnable(TIM4_BASE, 1);

    /* Set fixed duty cycles */
    PWM_SetDuty(TIM1_BASE, 1, 25U, arr1);   // 25% @ 500 Hz
    PWM_SetDuty(TIM2_BASE, 1, 50U, arr2);   // 50% @ 1 kHz
    PWM_SetDuty(TIM3_BASE, 1, 75U, arr3);   // 75% @ 2 kHz
    PWM_SetDuty(TIM4_BASE, 1, 90U, arr4);   // 90% @ 5 kHz

    while (1) {
        /* nothing — PWM runs in hardware */
    }
}
