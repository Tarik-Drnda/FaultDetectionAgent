#ifndef __USBD_CTLREQ_H
#define __USBD_CTLREQ_H

#include "usbd_def.h"

USBD_StatusTypeDef USBD_StdDevReq(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
USBD_StatusTypeDef USBD_StdItfReq(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
USBD_StatusTypeDef USBD_StdEPReq(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);

void USBD_CtlError(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
void USBD_ParseSetupRequest(USBD_SetupReqTypedef *req, uint8_t *pdata);
void USBD_GetString(uint8_t *desc, uint8_t *unicode, uint16_t *len);

/* Low Level functions - must be implemented in usbd_desc.c */
uint8_t *USBD_LL_GetDeviceDesc(uint16_t *length);
uint8_t *USBD_LL_GetLangIDStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetManufacturerStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetProductStrDesc(uint16_t *length);
uint8_t *USBD_LL_GetSerialStrDesc(uint16_t *length);

#endif /* __USBD_CTLREQ_H */
