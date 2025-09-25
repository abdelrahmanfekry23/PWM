/* pwm_interface.h */
#ifndef PWM_INTERFACE_H
#define PWM_INTERFACE_H

#include "pwm_config.h"

/* ===== Public API ===== */

/* Initialize a timer for PWM
   - base: TIMx base address (TIM2_BASE, TIM3_BASE, TIM4_BASE)
   - freq_hz: desired PWM frequency
   - arr_out: pointer to get the ARR value (for duty calculation)
*/
void PWM_TimerInit(unsigned int base, unsigned int freq_hz, unsigned int *arr_out);

/* Initialize a GPIO pin as Alternate Function Push-Pull
   - port_base: GPIOA_BASE / GPIOB_BASE
   - pin: 0..15
*/
void PWM_PinInit(unsigned int port_base, unsigned int pin);

/* Enable a PWM channel
   - base: TIMx base
   - channel: 1..4
*/
void PWM_ChannelEnable(unsigned int base, unsigned int channel);

/* Set duty cycle (0..100 percent) for a channel
   - base: TIMx base
   - channel: 1..4
   - duty_percent: 0..100
   - arr: the ARR value used for scaling
*/
void PWM_SetDuty(unsigned int base, unsigned int channel, unsigned int duty_percent, unsigned int arr);

#endif /* PWM_INTERFACE_H */
