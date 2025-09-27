/* pwm_prog.c */
#include "pwm_config.h"
#include "pwm_interface.h"

/* ---------- Local helpers ---------- */
static void enable_timer_clock(unsigned int base)
{
    if      (base == TIM2_BASE) { SET_BITS(RCC_APB1ENR, RCC_APB1ENR_TIM2EN); }
    else if (base == TIM3_BASE) { SET_BITS(RCC_APB1ENR, RCC_APB1ENR_TIM3EN); }
    else if (base == TIM4_BASE) { SET_BITS(RCC_APB1ENR, RCC_APB1ENR_TIM4EN); }
    else if (base == TIM1_BASE) { SET_BITS(RCC_APB2ENR, RCC_APB2ENR_TIM1EN); }
}

static void enable_gpio_clock(unsigned int port_base)
{
    /* Only A/B here */
    SET_BITS(RCC_APB2ENR, RCC_APB2ENR_AFIOEN);
    if      (port_base == GPIOA_BASE) { SET_BITS(RCC_APB2ENR, RCC_APB2ENR_IOPAEN); }
    else if (port_base == GPIOB_BASE) { SET_BITS(RCC_APB2ENR, RCC_APB2ENR_IOPBEN); }
}

/* ---------- Public API ---------- */
void PWM_TimerInit(unsigned int base, unsigned int freq_hz, unsigned int *arr_out)
{
    if (freq_hz == 0U) freq_hz = 1U;

    enable_timer_clock(base);

    /* Pick PSC so ARR fits 16-bit for requested frequency.
       psc_est ~= ceil(TIMCLK / (freq * 65536)) - 0  (integer-safe formula) */
    unsigned int psc_est =
        (unsigned int)(((unsigned long long)TIMX_CLK_HZ + (unsigned long long)freq_hz * 65535ULL)
                      / ((unsigned long long)freq_hz * 65536ULL));
    if (psc_est > 0xFFFFU) psc_est = 0xFFFFU;

    unsigned int timclk = (unsigned int)(TIMX_CLK_HZ / (psc_est + 1U));
    if (timclk == 0U) timclk = 1U;

    unsigned int arr = (unsigned int)(timclk / freq_hz);
    if (arr > 0U) arr -= 1U;
    if (arr == 0U) arr = 1U;          /* avoid ARR=0 (no period) */
    if (arr > 0xFFFFU) arr = 0xFFFFU; /* clamp */

    /* Stop timer while configuring */
    CLR_BITS(TIM_CR1(base), TIM_CR1_CEN);

    TIM_PSC(base) = psc_est;
    TIM_ARR(base) = arr;

    /* Enable ARR preload, latch PSC/ARR, keep counter stopped */
    SET_BITS(TIM_CR1(base), TIM_CR1_ARPE);
    SET_BITS(TIM_EGR(base), TIM_EGR_UG);

    if (arr_out) *arr_out = arr;
}

void PWM_PinInit(unsigned int port_base, unsigned int pin)
{
    enable_gpio_clock(port_base);

    unsigned int nib = GPIO_NIBBLE_POS(pin);
    if (pin < 8U) {
        /* CRL */
        if (port_base == GPIOA_BASE) {
            CLR_BITS(GPIOA_CRL, (GPIO_CRL_NIBBLE_MASK << nib));
            SET_BITS(GPIOA_CRL, ((unsigned int)GPIO_MODE_AF_PP_50MHz << nib));
        } else { /* GPIOB */
            CLR_BITS(GPIOB_CRL, (GPIO_CRL_NIBBLE_MASK << nib));
            SET_BITS(GPIOB_CRL, ((unsigned int)GPIO_MODE_AF_PP_50MHz << nib));
        }
    } else {
        /* CRH */
        nib -= 32U; /* (pin-8)*4 */
        if (port_base == GPIOA_BASE) {
            CLR_BITS(GPIOA_CRH, (GPIO_CRL_NIBBLE_MASK << nib));
            SET_BITS(GPIOA_CRH, ((unsigned int)GPIO_MODE_AF_PP_50MHz << nib));
        } else { /* GPIOB */
            CLR_BITS(GPIOB_CRH, (GPIO_CRL_NIBBLE_MASK << nib));
            SET_BITS(GPIOB_CRH, ((unsigned int)GPIO_MODE_AF_PP_50MHz << nib));
        }
    }
}

void PWM_ChannelEnable(unsigned int base, unsigned int channel)
{
    /* Configure PWM mode 1 + preload on the selected channel,
       enable channel output (active high). */
    switch (channel) {
        case 1:
            /* CCMR1: OC1M + OC1PE */
            CLR_BITS(TIM_CCMR1(base), (7U << 4));
            SET_BITS(TIM_CCMR1(base), TIM_CCMR_OCxM_PWM1 | TIM_CCMR_OCxPE);
            /* CCER: CC1E */
            SET_BITS(TIM_CCER(base), TIM_CCER_CC1E);
            TIM_CCR1(base) = 0U;
            break;

        case 2:
            /* CCMR1: OC2M + OC2PE (bits 12..8) */
            CLR_BITS(TIM_CCMR1(base), (7U << 12));
            SET_BITS(TIM_CCMR1(base), (TIM_CCMR_OCxM_PWM1 | TIM_CCMR_OCxPE) << 8);
            SET_BITS(TIM_CCER(base), TIM_CCER_CC2E);
            TIM_CCR2(base) = 0U;
            break;

        case 3:
            /* CCMR2: OC3M + OC3PE */
            CLR_BITS(TIM_CCMR2(base), (7U << 4));
            SET_BITS(TIM_CCMR2(base), TIM_CCMR_OCxM_PWM1 | TIM_CCMR_OCxPE);
            SET_BITS(TIM_CCER(base), TIM_CCER_CC3E);
            TIM_CCR3(base) = 0U;
            break;

        case 4:
            /* CCMR2: OC4M + OC4PE (bits 12..8) */
            CLR_BITS(TIM_CCMR2(base), (7U << 12));
            SET_BITS(TIM_CCMR2(base), (TIM_CCMR_OCxM_PWM1 | TIM_CCMR_OCxPE) << 8);
            SET_BITS(TIM_CCER(base), TIM_CCER_CC4E);
            TIM_CCR4(base) = 0U;
            break;

        default:
            return; /* invalid channel */
    }

    /* Latch config */
    SET_BITS(TIM_EGR(base), TIM_EGR_UG);

    /* For TIM1 (advanced), enable MOE so outputs are driven */
    if (base == TIM1_BASE) {
        SET_BITS(TIM_BDTR(base), TIM_BDTR_MOE);
    }

    /* Start timer (in case it was kept stopped by PWM_TimerInit) */
    SET_BITS(TIM_CR1(base), TIM_CR1_CEN);
}

void PWM_SetDuty(unsigned int base, unsigned int channel, unsigned int duty_percent, unsigned int arr)
{
    if (duty_percent > 100U) duty_percent = 100U;

    /* Use (arr+1) for scaling; cap to arr to avoid CCR=ARR+1 edge case in PWM1 */
    unsigned int period = arr + 1U;
    unsigned int ccr = (unsigned int)(((unsigned long long)period * duty_percent) / 100ULL);
    if (ccr > arr) ccr = arr;  /* safe cap for 100% request */

    switch (channel) {
        case 1: TIM_CCR1(base) = ccr; break;
        case 2: TIM_CCR2(base) = ccr; break;
        case 3: TIM_CCR3(base) = ccr; break;
        case 4: TIM_CCR4(base) = ccr; break;
        default: break;
    }

    /* Latch new CCR if preload is enabled */
    SET_BITS(TIM_EGR(base), TIM_EGR_UG);
}

