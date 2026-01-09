#ifndef __USBD_DESC_H
#define __USBD_DESC_H

#include "../Core/usbd_def.h"
#include "../Core/usbd_ctlreq.h"

#define DEVICE_ID1          (0x1FFFF7E8)
#define DEVICE_ID2          (0x1FFFF7EC)
#define DEVICE_ID3          (0x1FFFF7F0)

#define USB_SIZ_STRING_SERIAL       0x1A
#define USB_LEN_DEV_DESC            0x12
#define USB_LEN_LANGID_STR_DESC     0x04

#define USBD_IDX_MFC_STR            0x01
#define USBD_IDX_PRODUCT_STR        0x02
#define USBD_IDX_SERIAL_STR         0x03

// Descriptor functions
uint8_t *USBD_LL_GetDeviceDesc(uint16_t *length);
uint8_t *USBD_LL_GetLangIDStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetManufacturerStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetProductStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetSerialStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetConfigurationStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetInterfaceStrDesc(uint16_t *length);

#endif /* __USBD_DESC_H */
