/* pwm_config.h */
#ifndef PWM_CONFIG_H
#define PWM_CONFIG_H

/* ===== Basic helpers (no external deps) ===== */
#define BIT(n)                (1U << (n))
#define REG32(addr)           (*(volatile unsigned int *)(addr))
#define SET_BITS(reg, mask)   ((reg) |= (mask))
#define CLR_BITS(reg, mask)   ((reg) &= ~(mask))

/* ===== Clock assumptions =====
   - Typical Blue Pill: SYSCLK=72MHz, APB1=36MHz
   - Timers on APB1 (TIM2/3/4) get 2*APB1 when prescaler != 1 -> 72MHz
   - TIM1 is on APB2 and typically gets 72MHz as well.
   Set this to your *timer input clock* (Hz). If you run HSI@8MHz (no PLL),
   set TIMX_CLK_HZ to 8000000U.
*/
#define TIMX_CLK_HZ   72000000U

/* ===== RCC base & registers ===== */
#define RCC_BASE        0x40021000U
#define RCC_APB2ENR     REG32(RCC_BASE + 0x18U)
#define RCC_APB1ENR     REG32(RCC_BASE + 0x1CU)

/* RCC APB2ENR bits (GPIO/AFIO/TIM1) */
#define RCC_APB2ENR_AFIOEN   BIT(0)
#define RCC_APB2ENR_IOPAEN   BIT(2)
#define RCC_APB2ENR_IOPBEN   BIT(3)
#define RCC_APB2ENR_TIM1EN   BIT(11)

/* RCC APB1ENR bits (TIM2/3/4) */
#define RCC_APB1ENR_TIM2EN   BIT(0)
#define RCC_APB1ENR_TIM3EN   BIT(1)
#define RCC_APB1ENR_TIM4EN   BIT(2)

/* ===== AFIO (optional, no remap used here) ===== */
#define AFIO_BASE      0x40010000U
#define AFIO_MAPR      REG32(AFIO_BASE + 0x04U)

/* ===== GPIOA/GPIOB base & registers ===== */
#define GPIOA_BASE      0x40010800U
#define GPIOB_BASE      0x40010C00U

#define GPIOA_CRL       REG32(GPIOA_BASE + 0x00U)  /* pins 0..7  */
#define GPIOA_CRH       REG32(GPIOA_BASE + 0x04U)  /* pins 8..15 */
#define GPIOA_ODR       REG32(GPIOA_BASE + 0x0CU)

#define GPIOB_CRL       REG32(GPIOB_BASE + 0x00U)
#define GPIOB_CRH       REG32(GPIOB_BASE + 0x04U)
#define GPIOB_ODR       REG32(GPIOB_BASE + 0x0CU)

/* CRL/CRH nibble mask and AF output mode (50MHz, AF Push-Pull)
   Nibble per pin: [CNF1 CNF0 MODE1 MODE0]
   AF PP 50MHz: CNF=10, MODE=11 => 0b1011 = 0xB */
#define GPIO_CRL_NIBBLE_MASK   0xFU
#define GPIO_MODE_AF_PP_50MHz  0xBU
#define GPIO_NIBBLE_POS(pin)   ((unsigned int)((pin) % 8U) * 4U)

/* ===== TIM1/2/3/4 base & key registers ===== */
#define TIM1_BASE  0x40012C00U
#define TIM2_BASE  0x40000000U
#define TIM3_BASE  0x40000400U
#define TIM4_BASE  0x40000800U

#define TIM_CR1(base)   REG32((base) + 0x00U)
#define TIM_CR2(base)   REG32((base) + 0x04U)
#define TIM_SMCR(base)  REG32((base) + 0x08U)
#define TIM_DIER(base)  REG32((base) + 0x0CU)
#define TIM_SR(base)    REG32((base) + 0x10U)
#define TIM_EGR(base)   REG32((base) + 0x14U)
#define TIM_CCMR1(base) REG32((base) + 0x18U)  /* CH1, CH2 */
#define TIM_CCMR2(base) REG32((base) + 0x1CU)  /* CH3, CH4 */
#define TIM_CCER(base)  REG32((base) + 0x20U)
#define TIM_CNT(base)   REG32((base) + 0x24U)
#define TIM_PSC(base)   REG32((base) + 0x28U)
#define TIM_ARR(base)   REG32((base) + 0x2CU)
#define TIM_CCR1(base)  REG32((base) + 0x34U)
#define TIM_CCR2(base)  REG32((base) + 0x38U)
#define TIM_CCR3(base)  REG32((base) + 0x3CU)
#define TIM_CCR4(base)  REG32((base) + 0x40U)
/* Advanced TIM1 only */
#define TIM_BDTR(base)  REG32((base) + 0x44U)

/* TIM_CR1 bits */
#define TIM_CR1_CEN     BIT(0)   /* Counter enable */
#define TIM_CR1_ARPE    BIT(7)   /* Auto-reload preload enable */

/* TIM_EGR bits */
#define TIM_EGR_UG      BIT(0)   /* Update generation */

/* CCER enable bits (active high) */
#define TIM_CCER_CC1E   BIT(0)
#define TIM_CCER_CC2E   BIT(4)
#define TIM_CCER_CC3E   BIT(8)
#define TIM_CCER_CC4E   BIT(12)

/* CCMR Output compare mode fields:
   OCxM bits [6:4]: 110 = PWM mode 1, 111 = PWM mode 2
   OCxPE bit 3: preload enable */
#define TIM_CCMR_OCxM_PWM1   (6U << 4)
#define TIM_CCMR_OCxPE       BIT(3)

/* TIM1 BDTR */
#define TIM_BDTR_MOE     BIT(15)  /* Main output enable (advanced timer) */

/* ===== Default pin mapping (no remap) =====
   TIM1: CH1-PA8,  CH2-PA9,  CH3-PA10, CH4-PA11
   TIM2: CH1-PA0,  CH2-PA1,  CH3-PA2,  CH4-PA3
   TIM3: CH1-PA6,  CH2-PA7,  CH3-PB0,  CH4-PB1
   TIM4: CH1-PB6,  CH2-PB7,  CH3-PB8,  CH4-PB9
*/
#define PA0   0U
#define PA1   1U
#define PA2   2U
#define PA3   3U
#define PA6   6U
#define PA7   7U
#define PA8   8U
#define PA9   9U
#define PA10  10U
#define PA11  11U

#define PB0   0U
#define PB1   1U
#define PB6   6U
#define PB7   7U
#define PB8   8U
#define PB9   9U

#endif /* PWM_CONFIG_H */
