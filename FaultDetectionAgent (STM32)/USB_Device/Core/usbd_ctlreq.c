#include "usbd_ctlreq.h"
#include "usbd_ioreq.h"

static void USBD_GetDescriptor(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static void USBD_SetAddress(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static void USBD_SetConfig(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static void USBD_GetConfig(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static void USBD_GetStatus(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static void USBD_SetFeature(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static void USBD_ClrFeature(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);

USBD_StatusTypeDef USBD_StdDevReq(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    USBD_StatusTypeDef ret = USBD_OK;

    switch (req->bRequest) {
        case USB_REQ_GET_DESCRIPTOR:
            USBD_GetDescriptor(pdev, req);
            break;
        case USB_REQ_SET_ADDRESS:
            USBD_SetAddress(pdev, req);
            break;
        case USB_REQ_SET_CONFIGURATION:
            USBD_SetConfig(pdev, req);
            break;
        case USB_REQ_GET_CONFIGURATION:
            USBD_GetConfig(pdev, req);
            break;
        case USB_REQ_GET_STATUS:
            USBD_GetStatus(pdev, req);
            break;
        case USB_REQ_SET_FEATURE:
            USBD_SetFeature(pdev, req);
            break;
        case USB_REQ_CLEAR_FEATURE:
            USBD_ClrFeature(pdev, req);
            break;
        default:
            USBD_CtlError(pdev, req);
            break;
    }

    return ret;
}

USBD_StatusTypeDef USBD_StdItfReq(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    USBD_StatusTypeDef ret = USBD_OK;

    switch (pdev->dev_state) {
        case USBD_STATE_CONFIGURED:
            if (pdev->pClass->Setup != NULL) {
                ret = pdev->pClass->Setup(pdev, req);
            }
            if ((req->wLength == 0) && (ret == USBD_OK)) {
                USBD_CtlSendStatus(pdev);
            }
            break;
        default:
            USBD_CtlError(pdev, req);
            break;
    }

    return ret;
}

USBD_StatusTypeDef USBD_StdEPReq(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    uint8_t ep_addr;
    USBD_StatusTypeDef ret = USBD_OK;

    ep_addr = (uint8_t)(req->wIndex);

    switch (req->bRequest) {
        case USB_REQ_SET_FEATURE:
            switch (pdev->dev_state) {
                case USBD_STATE_ADDRESSED:
                    if ((ep_addr != 0x00) && (ep_addr != 0x80)) {
                        USBD_LL_StallEP(pdev, ep_addr);
                    }
                    break;
                case USBD_STATE_CONFIGURED:
                    if (req->wValue == USB_FEATURE_EP_HALT) {
                        if ((ep_addr != 0x00) && (ep_addr != 0x80)) {
                            USBD_LL_StallEP(pdev, ep_addr);
                        }
                    }
                    USBD_CtlSendStatus(pdev);
                    break;
                default:
                    USBD_CtlError(pdev, req);
                    break;
            }
            break;

        case USB_REQ_CLEAR_FEATURE:
            switch (pdev->dev_state) {
                case USBD_STATE_ADDRESSED:
                    if ((ep_addr != 0x00) && (ep_addr != 0x80)) {
                        USBD_LL_StallEP(pdev, ep_addr);
                    }
                    break;
                case USBD_STATE_CONFIGURED:
                    if (req->wValue == USB_FEATURE_EP_HALT) {
                        if ((ep_addr & 0x7F) != 0x00) {
                            USBD_LL_ClearStallEP(pdev, ep_addr);
                        }
                        USBD_CtlSendStatus(pdev);
                    }
                    break;
                default:
                    USBD_CtlError(pdev, req);
                    break;
            }
            break;

        case USB_REQ_GET_STATUS:
            switch (pdev->dev_state) {
                case USBD_STATE_ADDRESSED:
                    if ((ep_addr != 0x00) && (ep_addr != 0x80)) {
                        USBD_LL_StallEP(pdev, ep_addr);
                    }
                    break;
                case USBD_STATE_CONFIGURED:
                    pdev->dev_config_status = USBD_LL_IsStallEP(pdev, ep_addr) ? 0x0001 : 0x0000;
                    USBD_CtlSendData(pdev, (uint8_t *)&pdev->dev_config_status, 2);
                    break;
                default:
                    USBD_CtlError(pdev, req);
                    break;
            }
            break;

        default:
            break;
    }

    return ret;
}

static void USBD_GetDescriptor(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    uint16_t len;
    uint8_t *pbuf;

    switch (req->wValue >> 8) {
        case USB_DESC_TYPE_DEVICE:
            pbuf = (uint8_t *)USBD_LL_GetDeviceDesc(&len);
            break;
        case USB_DESC_TYPE_CONFIGURATION:
            if (pdev->pClass->GetFSConfigDescriptor != NULL) {
                pbuf = pdev->pClass->GetFSConfigDescriptor(&len);
            }
            break;
        case USB_DESC_TYPE_STRING:
            switch ((uint8_t)(req->wValue)) {
                case 0x00:
                    pbuf = (uint8_t *)USBD_LL_GetLangIDStrDesc(&len);
                    break;
                case 0x01:
                    pbuf = (uint8_t *)USBD_LL_GetManufacturerStrDesc(&len);
                    break;
                case 0x02:
                    pbuf = (uint8_t *)USBD_LL_GetProductStrDesc(&len);
                    break;
                case 0x03:
                    pbuf = (uint8_t *)USBD_LL_GetSerialStrDesc(&len);
                    break;
                default:
                    USBD_CtlError(pdev, req);
                    return;
            }
            break;
        default:
            USBD_CtlError(pdev, req);
            return;
    }

    if ((len != 0) && (req->wLength != 0)) {
        len = (len < req->wLength) ? len : req->wLength;
        USBD_CtlSendData(pdev, pbuf, len);
    }
}

static void USBD_SetAddress(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    uint8_t dev_addr;

    if ((req->wIndex == 0) && (req->wLength == 0)) {
        dev_addr = (uint8_t)(req->wValue) & 0x7F;

        if (pdev->dev_state == USBD_STATE_CONFIGURED) {
            USBD_CtlError(pdev, req);
        } else {
            pdev->dev_address = dev_addr;
            USBD_LL_SetUSBAddress(pdev, dev_addr);
            USBD_CtlSendStatus(pdev);

            if (dev_addr != 0) {
                pdev->dev_state = USBD_STATE_ADDRESSED;
            } else {
                pdev->dev_state = USBD_STATE_DEFAULT;
            }
        }
    } else {
        USBD_CtlError(pdev, req);
    }
}

static void USBD_SetConfig(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    static uint8_t cfgidx;

    cfgidx = (uint8_t)(req->wValue);

    if (cfgidx > USBD_MAX_NUM_CONFIGURATION) {
        USBD_CtlError(pdev, req);
    } else {
        switch (pdev->dev_state) {
            case USBD_STATE_ADDRESSED:
                if (cfgidx) {
                    pdev->dev_config = cfgidx;
                    pdev->dev_state = USBD_STATE_CONFIGURED;
                    if (pdev->pClass->Init(pdev, cfgidx) != USBD_OK) {
                        USBD_CtlError(pdev, req);
                        return;
                    }
                    USBD_CtlSendStatus(pdev);
                } else {
                    USBD_CtlSendStatus(pdev);
                }
                break;

            case USBD_STATE_CONFIGURED:
                if (cfgidx == 0) {
                    pdev->dev_state = USBD_STATE_ADDRESSED;
                    pdev->dev_config = cfgidx;
                    pdev->pClass->DeInit(pdev, cfgidx);
                    USBD_CtlSendStatus(pdev);
                } else if (cfgidx != pdev->dev_config) {
                    pdev->pClass->DeInit(pdev, pdev->dev_config);
                    pdev->dev_config = cfgidx;
                    if (pdev->pClass->Init(pdev, cfgidx) != USBD_OK) {
                        USBD_CtlError(pdev, req);
                        return;
                    }
                    USBD_CtlSendStatus(pdev);
                } else {
                    USBD_CtlSendStatus(pdev);
                }
                break;

            default:
                USBD_CtlError(pdev, req);
                break;
        }
    }
}

static void USBD_GetConfig(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    if (req->wLength != 1) {
        USBD_CtlError(pdev, req);
    } else {
        switch (pdev->dev_state) {
            case USBD_STATE_ADDRESSED:
                pdev->dev_default_config = 0;
                USBD_CtlSendData(pdev, (uint8_t *)&pdev->dev_default_config, 1);
                break;
            case USBD_STATE_CONFIGURED:
                USBD_CtlSendData(pdev, (uint8_t *)&pdev->dev_config, 1);
                break;
            default:
                USBD_CtlError(pdev, req);
                break;
        }
    }
}

static void USBD_GetStatus(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    switch (pdev->dev_state) {
        case USBD_STATE_ADDRESSED:
        case USBD_STATE_CONFIGURED:
            pdev->dev_config_status = 0;
            USBD_CtlSendData(pdev, (uint8_t *)&pdev->dev_config_status, 2);
            break;
        default:
            USBD_CtlError(pdev, req);
            break;
    }
}

static void USBD_SetFeature(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    if (req->wValue == USB_FEATURE_REMOTE_WAKEUP) {
        pdev->dev_remote_wakeup = 1;
        USBD_CtlSendStatus(pdev);
    }
}

static void USBD_ClrFeature(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    switch (pdev->dev_state) {
        case USBD_STATE_ADDRESSED:
        case USBD_STATE_CONFIGURED:
            if (req->wValue == USB_FEATURE_REMOTE_WAKEUP) {
                pdev->dev_remote_wakeup = 0;
                USBD_CtlSendStatus(pdev);
            }
            break;
        default:
            USBD_CtlError(pdev, req);
            break;
    }
}

void USBD_ParseSetupRequest(USBD_SetupReqTypedef *req, uint8_t *pdata) {
    req->bmRequest = *(uint8_t *)(pdata);
    req->bRequest = *(uint8_t *)(pdata + 1);
    req->wValue = (*(uint8_t *)(pdata + 2)) | (*(uint8_t *)(pdata + 3) << 8);
    req->wIndex = (*(uint8_t *)(pdata + 4)) | (*(uint8_t *)(pdata + 5) << 8);
    req->wLength = (*(uint8_t *)(pdata + 6)) | (*(uint8_t *)(pdata + 7) << 8);
}

void USBD_CtlError(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    USBD_LL_StallEP(pdev, 0x80);
    USBD_LL_StallEP(pdev, 0);
}

void USBD_GetString(uint8_t *desc, uint8_t *unicode, uint16_t *len) {
    uint8_t idx = 0;

    if (desc != NULL) {
        *len = (uint16_t)strlen((char *)desc) * 2 + 2;
        unicode[idx++] = *len;
        unicode[idx++] = USB_DESC_TYPE_STRING;

        while (*desc != '\0') {
            unicode[idx++] = *desc++;
            unicode[idx++] = 0x00;
        }
    }
}
