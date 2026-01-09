#include "usb_device.h"
#include "../Core/usbd_core.h"
#include "usbd_desc.h"
#include "../Class/usbd_cdc.h"
#include "usbd_cdc_if.h"

USBD_HandleTypeDef hUsbDeviceFS;

extern void Error_Handler(void);

void MX_USB_DEVICE_Init(void) {
    // Init Device Library
    if (USBD_Init(&hUsbDeviceFS, &USBD_CDC) != USBD_OK) {
        Error_Handler();
    }

    // Register the CDC class
    if (USBD_RegisterClass(&hUsbDeviceFS, &USBD_CDC) != USBD_OK) {
        Error_Handler();
    }

    // Add CDC Interface Class
    if (USBD_CDC_RegisterInterface(&hUsbDeviceFS, &USBD_Interface_fops_FS) != USBD_OK) {
        Error_Handler();
    }

    // Start Device Process
    if (USBD_Start(&hUsbDeviceFS) != USBD_OK) {
        Error_Handler();
    }
}
