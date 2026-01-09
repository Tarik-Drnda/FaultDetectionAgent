#include "../Core/usbd_core.h"
#include "../../AiAgent/Infrastructure/Boot/stm32f1xx.h"

// USB Peripheral registers
#define USB_BASE    0x40005C00UL

typedef struct {
    __IO uint16_t EP0R;
    __IO uint16_t RESERVED0;
    __IO uint16_t EP1R;
    __IO uint16_t RESERVED1;
    __IO uint16_t EP2R;
    __IO uint16_t RESERVED2;
    __IO uint16_t EP3R;
    __IO uint16_t RESERVED3;
    __IO uint16_t EP4R;
    __IO uint16_t RESERVED4;
    __IO uint16_t EP5R;
    __IO uint16_t RESERVED5;
    __IO uint16_t EP6R;
    __IO uint16_t RESERVED6;
    __IO uint16_t EP7R;
    __IO uint16_t RESERVED7;
    __IO uint16_t CNTR;
    __IO uint16_t RESERVED8;
    __IO uint16_t ISTR;
    __IO uint16_t RESERVED9;
    __IO uint16_t FNR;
    __IO uint16_t RESERVED10;
    __IO uint16_t DADDR;
    __IO uint16_t RESERVED11;
    __IO uint16_t BTABLE;
} USB_TypeDef;

#define USB ((USB_TypeDef *) USB_BASE)

// Minimal PMA (Packet Memory Area) management
#define PMA_ADDR 0x40006000UL

// Initialize the Low Level portion of the Device driver
USBD_StatusTypeDef USBD_LL_Init(USBD_HandleTypeDef *pdev) {
    // Enable USB clock
    RCC->APB1ENR |= (1 << 23);

    // Configure USB pins (PA11 = D-, PA12 = D+)
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // PA11 and PA12 as alternate function
    GPIOA->CRH &= ~(0xFF << 12);
    GPIOA->CRH |= (0xBB << 12);

    // Enable NVIC for USB
    NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);

    // Link the driver to the stack
    pdev->pData = NULL;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_DeInit(USBD_HandleTypeDef *pdev) {
    // Disable USB clock
    RCC->APB1ENR &= ~(1 << 23);
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Start(USBD_HandleTypeDef *pdev) {
    // Reset USB
    USB->CNTR = 0x0001;  // FRES

    // Small delay for reset
    for (volatile int i = 0; i < 100; i++);

    // Clear reset
    USB->CNTR = 0x0000;

    // Clear pending interrupts
    USB->ISTR = 0x0000;

    // Enable USB interrupts
    USB->CNTR = 0xBF00;  // CTRM, WKUPM, SUSPM, ERRM, RESETM

    // STM32F1 doesn't have BCDR - D+ pull-up is typically controlled externally
    // or by setting the correct USB enable bit

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Stop(USBD_HandleTypeDef *pdev) {
    // Power down USB
    USB->CNTR = 0x0003;  // FRES + PDWN

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_OpenEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr, uint8_t ep_type, uint16_t ep_mps) {
    // Simplified endpoint opening
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_CloseEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_FlushEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_StallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_ClearStallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
    return USBD_OK;
}

uint8_t USBD_LL_IsStallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
    return 0;
}

USBD_StatusTypeDef USBD_LL_SetUSBAddress(USBD_HandleTypeDef *pdev, uint8_t dev_addr) {
    USB->DADDR = 0x0080 | dev_addr;
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Transmit(USBD_HandleTypeDef *pdev, uint8_t ep_addr, uint8_t *pbuf, uint16_t size) {
    // Simplified transmit
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_PrepareReceive(USBD_HandleTypeDef *pdev, uint8_t ep_addr, uint8_t *pbuf, uint16_t size) {
    // Simplified receive
    return USBD_OK;
}

uint32_t USBD_LL_GetRxDataSize(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
    return 0;
}

// USB Interrupt Handler (minimal)
void USB_LP_CAN1_RX0_IRQHandler(void) {
    extern USBD_HandleTypeDef hUsbDeviceFS;
    uint16_t istr = USB->ISTR;

    if (istr & 0x0400) {  // RESET
        USB->ISTR = ~0x0400;
        USBD_LL_Reset(&hUsbDeviceFS);
    }

    if (istr & 0x0200) {  // SUSP
        USB->ISTR = ~0x0200;
        USBD_LL_Suspend(&hUsbDeviceFS);
    }

    if (istr & 0x0100) {  // WKUP
        USB->ISTR = ~0x0100;
        USBD_LL_Resume(&hUsbDeviceFS);
    }

    if (istr & 0x8000) {  // CTR
        // Handle data transfer
    }
}
