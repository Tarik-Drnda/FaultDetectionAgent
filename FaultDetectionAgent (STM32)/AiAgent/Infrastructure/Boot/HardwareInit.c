#include "HardwareInit.h"

// Global tick counter for timing
static volatile uint32_t g_tick_count = 0;

// ============================================================================
// SYSTEM CLOCK CONFIGURATION
// ============================================================================

void SystemClock_Config(void) {
    // Enable HSI (8 MHz internal oscillator)
    RCC->CR |= RCC_CR_HSION;
    while (!(RCC->CR & RCC_CR_HSIRDY));

    // Configure Flash latency for 64 MHz
    FLASH->ACR |= FLASH_ACR_LATENCY_2;

    // Configure PLL: HSI/2 * 16 = 64 MHz
    RCC->CFGR &= ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL);
    RCC->CFGR |= RCC_CFGR_PLLSRC_HSI_Div2;  // HSI/2 as PLL source
    RCC->CFGR |= RCC_CFGR_PLLMULL16;        // Multiply by 16

    // Enable PLL
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    // Configure bus clocks
    RCC->CFGR |= RCC_CFGR_HPRE_DIV1;   // AHB = 64 MHz
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;  // APB1 = 32 MHz
    RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;  // APB2 = 64 MHz

    // Select PLL as system clock
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
}

// ============================================================================
// SYSTICK TIMER (for delays and GetTick)
// ============================================================================

void SysTick_Init(void) {
    // Configure SysTick for 1ms interrupts at 64 MHz
    SysTick->LOAD = 64000 - 1;  // 64 MHz / 64000 = 1 kHz (1ms)
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |  // Use processor clock
                    SysTick_CTRL_TICKINT_Msk |    // Enable interrupt
                    SysTick_CTRL_ENABLE_Msk;      // Enable SysTick
}

// SysTick interrupt handler
void SysTick_Handler(void) {
    g_tick_count++;
}

uint32_t GetTick(void) {
    return g_tick_count;
}

void Delay_Ms(uint32_t ms) {
    uint32_t start = GetTick();
    while ((GetTick() - start) < ms);
}

// ============================================================================
// GPIO CONFIGURATION
// ============================================================================

void GPIO_Init(void) {
    // Enable GPIO clocks
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;  // Port A
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;  // Port C

    // Configure PA5 (WARNING_LED) as output push-pull, 10 MHz
    GPIOA->CRL &= ~(GPIO_CRL_CNF5 | GPIO_CRL_MODE5);
    GPIOA->CRL |= GPIO_CRL_MODE5_0;  // 10 MHz output
    GPIOA->BSRR = GPIO_BSRR_BR5;     // Set low initially

    // Configure PC13 (SAFE_MODE) as output push-pull, 10 MHz
    GPIOC->CRH &= ~(GPIO_CRH_CNF13 | GPIO_CRH_MODE13);
    GPIOC->CRH |= GPIO_CRH_MODE13_0;  // 10 MHz output
    GPIOC->BSRR = GPIO_BSRR_BR13;     // Set low initially
}

void GPIO_WritePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, uint8_t PinState) {
    if (PinState == GPIO_PIN_SET) {
        GPIOx->BSRR = GPIO_Pin;  // Set bit
    } else {
        GPIOx->BSRR = (GPIO_Pin << 16);  // Reset bit
    }
}

void GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin) {
    GPIOx->ODR ^= GPIO_Pin;
}

// ============================================================================
// ADC CONFIGURATION
// ============================================================================

void ADC_Init(void) {
    // Enable ADC1 clock
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    // Enable GPIOA clock for ADC pins
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // Configure PA0 as analog input (for voltage sensing)
    GPIOA->CRL &= ~(GPIO_CRL_CNF0 | GPIO_CRL_MODE0);
    GPIOA->CRL |= GPIO_CRL_CNF0_1;  // Analog mode

    // ADC clock prescaler: PCLK2/6 = 64MHz/6 ≈ 10.7 MHz
    RCC->CFGR &= ~RCC_CFGR_ADCPRE;
    RCC->CFGR |= RCC_CFGR_ADCPRE_DIV6;

    // Reset ADC1 configuration
    ADC1->CR1 = 0;
    ADC1->CR2 = 0;

    // Enable temperature sensor and Vrefint
    ADC1->CR2 |= ADC_CR2_TSVREFE;

    // Configure ADC
    ADC1->CR2 |= ADC_CR2_ADON;  // Turn on ADC
    Delay_Ms(1);  // Wait for ADC to stabilize

    // Calibrate ADC
    ADC1->CR2 |= ADC_CR2_CAL;
    while (ADC1->CR2 & ADC_CR2_CAL);

    // Set sample time for all channels (239.5 cycles for accuracy)
    ADC1->SMPR1 = 0x00FFFFFF;  // Channels 10-17
    ADC1->SMPR2 = 0x3FFFFFFF;  // Channels 0-9
}

uint16_t ADC_Read(uint8_t channel) {
    // Select channel
    ADC1->SQR3 = channel & 0x1F;
    ADC1->SQR1 = 0;  // 1 conversion

    // Start conversion
    ADC1->CR2 |= ADC_CR2_ADON;

    // Wait for conversion to complete
    uint32_t timeout = 10000;
    while (!(ADC1->SR & ADC_SR_EOC) && timeout--);

    // Read result
    return (uint16_t)ADC1->DR;
}

// ============================================================================
// MASTER INIT
// ============================================================================

void Hardware_Init(void) {
    // 1. Configure system clock
    SystemClock_Config();

    // 2. Initialize SysTick for timing
    SysTick_Init();

    // 3. Initialize GPIO
    GPIO_Init();

    GPIO_TestLeds_Init();  /* DODAJ */
    Servo_Init();          /* DODAJ */

    // 4. Initialize ADC
    ADC_Init();

    // 5. Initialize UART
    UART_Init();
}

    // ============================================================================
    // UART CONFIGURATION (USART1: PA9=TX, PA10=RX)
    // ============================================================================

    void UART_Init(void) {
        // Enable USART1 and GPIOA clocks
        RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

        // Configure PA9 (TX) as alternate function push-pull
        GPIOA->CRH &= ~(0xF << 4);  // Clear bits for PA9
        GPIOA->CRH |= (0xB << 4);   // AF output push-pull, 50MHz

        // Configure PA10 (RX) as input floating
        GPIOA->CRH &= ~(0xF << 8);  // Clear bits for PA10
        GPIOA->CRH |= (0x4 << 8);   // Floating input

        // Configure USART1
        // Baud rate = 115200 at 64 MHz: BRR = 64000000 / 115200 = 555.56 ≈ 556
        USART1->BRR = 556;

        // Enable USART, TX, RX
        USART1->CR1 = (1 << 13) |  // UE: USART enable
                      (1 << 3)  |  // TE: Transmitter enable
                      (1 << 2);    // RE: Receiver enable
    }

    void UART_SendByte(uint8_t data) {
        // Wait for TX buffer to be empty
        while (!(USART1->SR & (1 << 7)));

        // Send data
        USART1->DR = data;
    }

    void UART_SendString(const char* str) {
        while (*str) {
            UART_SendByte(*str++);
        }
    }

   void GPIO_TestLeds_Init(void) {
            /* Enable GPIOB clock */
            RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

            /* PB0, PB1 as output push-pull */
            GPIOB->CRL &= ~(0xFF << 0);  /* Clear PB0, PB1 */
            GPIOB->CRL |= (0x03 << 0);   /* PB0 output 50MHz */
            GPIOB->CRL |= (0x03 << 4);   /* PB1 output 50MHz */

            /* Start with LEDs off */
            GPIOB->BRR = LED_NORMAL_Pin | LED_WARNING_Pin;
        }



/* ============== SERVO PWM on PA8 (TIM1 CH1) ============== */

   void Servo_Init(void) {
       /* Enable GPIOA and TIM1 clock */
       RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_TIM1EN;

       /* PA8 as alternate function push-pull */
       GPIOA->CRH &= ~(0x0F << 0);
       GPIOA->CRH |= (0x0B << 0);  /* AF push-pull, 50MHz */

       /* TIM1 PWM configuration for servo (50Hz) */
       /* 64MHz / 64 / 20000 = 50Hz */
       TIM1->PSC = 64 - 1;
       TIM1->ARR = 20000 - 1;  /* 20ms period */

       /* Channel 1 PWM mode 1 */
       TIM1->CCMR1 &= ~TIM_CCMR1_OC1M;
       TIM1->CCMR1 |= (0x06 << 4);  /* PWM mode 1 */
       TIM1->CCMR1 |= TIM_CCMR1_OC1PE;  /* Preload enable */

       /* Enable channel 1 output */
       TIM1->CCER |= TIM_CCER_CC1E;

       /* Enable main output (required for TIM1) */
       TIM1->BDTR |= TIM_BDTR_MOE;

       /* Start timer */
       TIM1->CR1 |= TIM_CR1_CEN;

       /* Set servo to 0 degrees */
       Servo_SetAngle(0);
   }

   void Servo_SetAngle(uint8_t angle) {
       /* Servo pulse: 0.5ms (0°) to 2.5ms (180°) */
       /* At 50Hz, 20ms period */
       /* 0° = 500us = 500 ticks */
       /* 180° = 2500us = 2500 ticks */

       if (angle > 180) angle = 180;

       uint16_t pulse = 500 + (angle * 2000 / 180);
       TIM1->CCR1 = pulse;
   }
