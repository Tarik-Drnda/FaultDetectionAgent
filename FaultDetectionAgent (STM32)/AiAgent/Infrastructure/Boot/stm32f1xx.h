#ifndef STM32F1XX_H
#define STM32F1XX_H

#include <stdint.h>

// ============================================================================
// Core Peripheral Access
// ============================================================================

#define __IO volatile
#define __I  volatile const

// ============================================================================
// RCC (Reset and Clock Control)
// ============================================================================

typedef struct {
    __IO uint32_t CR;           // Clock control register
    __IO uint32_t CFGR;         // Clock configuration register
    __IO uint32_t CIR;          // Clock interrupt register
    __IO uint32_t APB2RSTR;     // APB2 peripheral reset register
    __IO uint32_t APB1RSTR;     // APB1 peripheral reset register
    __IO uint32_t AHBENR;       // AHB peripheral clock enable register
    __IO uint32_t APB2ENR;      // APB2 peripheral clock enable register
    __IO uint32_t APB1ENR;      // APB1 peripheral clock enable register
    __IO uint32_t BDCR;         // Backup domain control register
    __IO uint32_t CSR;          // Control/status register
} RCC_TypeDef;

// ============================================================================
// GPIO (General Purpose I/O)
// ============================================================================

typedef struct {
    __IO uint32_t CRL;          // Port configuration register low
    __IO uint32_t CRH;          // Port configuration register high
    __I  uint32_t IDR;          // Port input data register
    __IO uint32_t ODR;          // Port output data register
    __IO uint32_t BSRR;         // Port bit set/reset register
    __IO uint32_t BRR;          // Port bit reset register
    __IO uint32_t LCKR;         // Port configuration lock register
} GPIO_TypeDef;

// ============================================================================
// ADC (Analog to Digital Converter)
// ============================================================================

typedef struct {
    __IO uint32_t SR;           // Status register
    __IO uint32_t CR1;          // Control register 1
    __IO uint32_t CR2;          // Control register 2
    __IO uint32_t SMPR1;        // Sample time register 1
    __IO uint32_t SMPR2;        // Sample time register 2
    __IO uint32_t JOFR1;        // Injected channel data offset register 1
    __IO uint32_t JOFR2;        // Injected channel data offset register 2
    __IO uint32_t JOFR3;        // Injected channel data offset register 3
    __IO uint32_t JOFR4;        // Injected channel data offset register 4
    __IO uint32_t HTR;          // Watchdog higher threshold register
    __IO uint32_t LTR;          // Watchdog lower threshold register
    __IO uint32_t SQR1;         // Regular sequence register 1
    __IO uint32_t SQR2;         // Regular sequence register 2
    __IO uint32_t SQR3;         // Regular sequence register 3
    __IO uint32_t JSQR;         // Injected sequence register
    __IO uint32_t JDR1;         // Injected data register 1
    __IO uint32_t JDR2;         // Injected data register 2
    __IO uint32_t JDR3;         // Injected data register 3
    __IO uint32_t JDR4;         // Injected data register 4
    __IO uint32_t DR;           // Regular data register
} ADC_TypeDef;

// ============================================================================
// USART (Universal Synchronous Asynchronous Receiver Transmitter)
// ============================================================================

typedef struct {
    __IO uint32_t SR;           // Status register
    __IO uint32_t DR;           // Data register
    __IO uint32_t BRR;          // Baud rate register
    __IO uint32_t CR1;          // Control register 1
    __IO uint32_t CR2;          // Control register 2
    __IO uint32_t CR3;          // Control register 3
    __IO uint32_t GTPR;         // Guard time and prescaler register
} USART_TypeDef;

// ============================================================================
// FLASH Memory
// ============================================================================

typedef struct {
    __IO uint32_t ACR;          // Access control register
    __IO uint32_t KEYR;         // FPEC key register
    __IO uint32_t OPTKEYR;      // Flash OPTKEY register
    __IO uint32_t SR;           // Status register
    __IO uint32_t CR;           // Control register
    __IO uint32_t AR;           // Address register
    __IO uint32_t RESERVED;
    __IO uint32_t OBR;          // Option byte register
    __IO uint32_t WRPR;         // Write protection register
} FLASH_TypeDef;

// ============================================================================
// SysTick Timer
// ============================================================================

typedef struct {
    __IO uint32_t CTRL;         // Control and Status Register
    __IO uint32_t LOAD;         // Reload Value Register
    __IO uint32_t VAL;          // Current Value Register
    __I  uint32_t CALIB;        // Calibration Register
} SysTick_Type;

// ============================================================================
// Memory Map
// ============================================================================

#define PERIPH_BASE           0x40000000UL
#define APB1PERIPH_BASE       PERIPH_BASE
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x00010000UL)
#define AHBPERIPH_BASE        (PERIPH_BASE + 0x00020000UL)

// AHB peripherals
#define RCC_BASE              (AHBPERIPH_BASE + 0x00001000UL)
#define FLASH_R_BASE          (AHBPERIPH_BASE + 0x00002000UL)

// APB2 peripherals
#define GPIOA_BASE            (APB2PERIPH_BASE + 0x00000800UL)
#define GPIOB_BASE            (APB2PERIPH_BASE + 0x00000C00UL)
#define GPIOC_BASE            (APB2PERIPH_BASE + 0x00001000UL)
#define ADC1_BASE             (APB2PERIPH_BASE + 0x00002400UL)
#define USART1_BASE           (APB2PERIPH_BASE + 0x00003800UL)

// Core peripherals
#define SCS_BASE              0xE000E000UL
#define SysTick_BASE          (SCS_BASE + 0x0010UL)
#define NVIC_BASE             (SCS_BASE + 0x0100UL)
#define SCB_BASE              (SCS_BASE + 0x0D00UL)

// ============================================================================
// Peripheral Declarations
// ============================================================================

#define RCC                   ((RCC_TypeDef *) RCC_BASE)
#define GPIOA                 ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB                 ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC                 ((GPIO_TypeDef *) GPIOC_BASE)
#define ADC1                  ((ADC_TypeDef *) ADC1_BASE)
#define FLASH                 ((FLASH_TypeDef *) FLASH_R_BASE)
#define SysTick               ((SysTick_Type *) SysTick_BASE)
#define USART1                ((USART_TypeDef *) USART1_BASE)

// ============================================================================
// RCC Register Bit Definitions
// ============================================================================

// CR register
#define RCC_CR_HSION          0x00000001UL
#define RCC_CR_HSIRDY         0x00000002UL
#define RCC_CR_PLLON          0x01000000UL
#define RCC_CR_PLLRDY         0x02000000UL

// CFGR register
#define RCC_CFGR_SW           0x00000003UL
#define RCC_CFGR_SW_PLL       0x00000002UL
#define RCC_CFGR_SWS          0x0000000CUL
#define RCC_CFGR_SWS_PLL      0x00000008UL
#define RCC_CFGR_HPRE_DIV1    0x00000000UL
#define RCC_CFGR_PPRE1_DIV2   0x00000400UL
#define RCC_CFGR_PPRE2_DIV1   0x00000000UL
#define RCC_CFGR_ADCPRE       0x0000C000UL
#define RCC_CFGR_ADCPRE_DIV6  0x00008000UL
#define RCC_CFGR_PLLSRC       0x00010000UL
#define RCC_CFGR_PLLSRC_HSI_Div2  0x00000000UL
#define RCC_CFGR_PLLMULL      0x003C0000UL
#define RCC_CFGR_PLLMULL16    0x00380000UL

// APB2ENR register
#define RCC_APB2ENR_IOPAEN    0x00000004UL
#define RCC_APB2ENR_IOPBEN    0x00000008UL
#define RCC_APB2ENR_IOPCEN    0x00000010UL
#define RCC_APB2ENR_ADC1EN    0x00000200UL
#define RCC_APB2ENR_USART1EN  0x00004000UL

// ============================================================================
// GPIO Register Bit Definitions
// ============================================================================

// CRL register
#define GPIO_CRL_MODE0        0x00000003UL
#define GPIO_CRL_CNF0         0x0000000CUL
#define GPIO_CRL_CNF0_1       0x00000008UL
#define GPIO_CRL_MODE5        0x00000300UL
#define GPIO_CRL_CNF5         0x00000C00UL
#define GPIO_CRL_MODE5_0      0x00000100UL

// CRH register
#define GPIO_CRH_MODE13       0x00300000UL
#define GPIO_CRH_CNF13        0x00C00000UL
#define GPIO_CRH_MODE13_0     0x00100000UL

// BSRR register
#define GPIO_BSRR_BR5         0x00200000UL
#define GPIO_BSRR_BR13        0x20000000UL

// GPIO Pin definitions
#define GPIO_PIN_0            0x0001U
#define GPIO_PIN_1            0x0002U
#define GPIO_PIN_2            0x0004U
#define GPIO_PIN_3            0x0008U
#define GPIO_PIN_4            0x0010U
#define GPIO_PIN_5            0x0020U
#define GPIO_PIN_6            0x0040U
#define GPIO_PIN_7            0x0080U
#define GPIO_PIN_8            0x0100U
#define GPIO_PIN_9            0x0200U
#define GPIO_PIN_10           0x0400U
#define GPIO_PIN_11           0x0800U
#define GPIO_PIN_12           0x1000U
#define GPIO_PIN_13           0x2000U
#define GPIO_PIN_14           0x4000U
#define GPIO_PIN_15           0x8000U

// ============================================================================
// ADC Register Bit Definitions
// ============================================================================

#define ADC_SR_EOC            0x00000002UL
#define ADC_CR2_ADON          0x00000001UL
#define ADC_CR2_CAL           0x00000004UL
#define ADC_CR2_TSVREFE       0x00800000UL

// ============================================================================
// FLASH Register Bit Definitions
// ============================================================================

#define FLASH_ACR_LATENCY_2   0x00000002UL

// ============================================================================
// SysTick Register Bit Definitions
// ============================================================================

#define SysTick_CTRL_ENABLE_Msk     0x00000001UL
#define SysTick_CTRL_TICKINT_Msk    0x00000002UL
#define SysTick_CTRL_CLKSOURCE_Msk  0x00000004UL

// USB Helper Macros
#define LOBYTE(x)  ((uint8_t)((x) & 0x00FFU))
#define HIBYTE(x)  ((uint8_t)(((x) & 0xFF00U) >> 8U))
#define UNUSED(x)  ((void)(x))

// Descriptor indices
#define USBD_IDX_MFC_STR        0x01
#define USBD_IDX_PRODUCT_STR    0x02
#define USBD_IDX_SERIAL_STR     0x03

// IRQ Numbers
#define USB_LP_CAN1_RX0_IRQn    20

static inline void NVIC_EnableIRQ(uint8_t IRQn) {
    __IO uint32_t* ISER = (__IO uint32_t*)0xE000E100UL;
    ISER[IRQn >> 5] = (1UL << (IRQn & 0x1FUL));
}

// USB BCDR register
#define USB_BCDR (*(__IO uint16_t*)(USB_BASE + 0x18))

// ============================================================================
// NVIC Functions
// ============================================================================

static inline void NVIC_SystemReset(void) {
    __IO uint32_t* AIRCR = (__IO uint32_t*)0xE000ED0CUL;
    *AIRCR = 0x05FA0004UL;
    while(1); // Wait for reset
}

static inline void __disable_irq(void) {
    __asm volatile ("cpsid i" : : : "memory");
}

static inline void __enable_irq(void) {
    __asm volatile ("cpsie i" : : : "memory");
}

// ============================================================================
// TIM (Timer)
// ============================================================================

typedef struct {
    __IO uint32_t CR1;          // Control register 1
    __IO uint32_t CR2;          // Control register 2
    __IO uint32_t SMCR;         // Slave mode control register
    __IO uint32_t DIER;         // DMA/Interrupt enable register
    __IO uint32_t SR;           // Status register
    __IO uint32_t EGR;          // Event generation register
    __IO uint32_t CCMR1;        // Capture/compare mode register 1
    __IO uint32_t CCMR2;        // Capture/compare mode register 2
    __IO uint32_t CCER;         // Capture/compare enable register
    __IO uint32_t CNT;          // Counter
    __IO uint32_t PSC;          // Prescaler
    __IO uint32_t ARR;          // Auto-reload register
    __IO uint32_t RCR;          // Repetition counter register (TIM1 only)
    __IO uint32_t CCR1;         // Capture/compare register 1
    __IO uint32_t CCR2;         // Capture/compare register 2
    __IO uint32_t CCR3;         // Capture/compare register 3
    __IO uint32_t CCR4;         // Capture/compare register 4
    __IO uint32_t BDTR;         // Break and dead-time register (TIM1 only)
    __IO uint32_t DCR;          // DMA control register
    __IO uint32_t DMAR;         // DMA address for full transfer
} TIM_TypeDef;

// Timer base addresses
#define TIM1_BASE             (APB2PERIPH_BASE + 0x00002C00UL)
#define TIM2_BASE             (APB1PERIPH_BASE + 0x00000000UL)
#define TIM3_BASE             (APB1PERIPH_BASE + 0x00000400UL)
#define TIM4_BASE             (APB1PERIPH_BASE + 0x00000800UL)

// Timer declarations
#define TIM1                  ((TIM_TypeDef *) TIM1_BASE)
#define TIM2                  ((TIM_TypeDef *) TIM2_BASE)
#define TIM3                  ((TIM_TypeDef *) TIM3_BASE)
#define TIM4                  ((TIM_TypeDef *) TIM4_BASE)

// RCC APB2ENR - Timer clock enable
#define RCC_APB2ENR_TIM1EN    0x00000800UL
#define RCC_APB2ENR_AFIOEN    0x00000001UL

// RCC APB1ENR - Timer clock enable
#define RCC_APB1ENR_TIM2EN    0x00000001UL
#define RCC_APB1ENR_TIM3EN    0x00000002UL
#define RCC_APB1ENR_TIM4EN    0x00000004UL

// TIM CR1 register bits
#define TIM_CR1_CEN           0x0001U      // Counter enable
#define TIM_CR1_ARPE          0x0080U      // Auto-reload preload enable

// TIM CCMR1 register bits
#define TIM_CCMR1_OC1M        0x0070U      // Output compare 1 mode
#define TIM_CCMR1_OC1M_Pos    4U
#define TIM_CCMR1_OC1PE       0x0008U      // Output compare 1 preload enable
#define TIM_CCMR1_OC2M        0x7000U      // Output compare 2 mode
#define TIM_CCMR1_OC2PE       0x0800U      // Output compare 2 preload enable

// TIM CCER register bits
#define TIM_CCER_CC1E         0x0001U      // Capture/Compare 1 output enable
#define TIM_CCER_CC2E         0x0010U      // Capture/Compare 2 output enable
#define TIM_CCER_CC3E         0x0100U      // Capture/Compare 3 output enable
#define TIM_CCER_CC4E         0x1000U      // Capture/Compare 4 output enable

// TIM BDTR register bits (TIM1 only - advanced timer)
#define TIM_BDTR_MOE          0x8000U      // Main output enable


#endif /* STM32F1XX_H */
