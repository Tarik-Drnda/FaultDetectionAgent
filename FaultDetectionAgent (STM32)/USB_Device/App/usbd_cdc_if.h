#ifndef __USBD_CDC_IF_H
#define __USBD_CDC_IF_H

#include "../Class/usbd_cdc.h"

// CDC Interface callback
extern USBD_CDC_ItfTypeDef USBD_Interface_fops_FS;

// Buffer for received data
#define APP_RX_DATA_SIZE  512
#define APP_TX_DATA_SIZE  512

uint8_t CDC_Transmit_FS(uint8_t* Buf, uint16_t Len);

#endif /* __USBD_CDC_IF_H */
