#include "usbd_core.h"
#include "usbd_ctlreq.h"
#include "usbd_ioreq.h"

USBD_StatusTypeDef USBD_Init(USBD_HandleTypeDef *pdev, USBD_ClassTypeDef *pclass) {
    // Register class
    pdev->pClass = pclass;
    pdev->dev_state = USBD_STATE_DEFAULT;

    // Initialize low level driver
    USBD_LL_Init(pdev);

    return USBD_OK;
}

USBD_StatusTypeDef USBD_DeInit(USBD_HandleTypeDef *pdev) {
    // Set Default State
    pdev->dev_state = USBD_STATE_DEFAULT;

    // Free Class Resources
    if (pdev->pClass != NULL) {
        pdev->pClass->DeInit(pdev, pdev->dev_config);
    }

    // Stop the low level driver
    USBD_LL_Stop(pdev);

    // Initialize low level driver
    USBD_LL_DeInit(pdev);

    return USBD_OK;
}

USBD_StatusTypeDef USBD_RegisterClass(USBD_HandleTypeDef *pdev, USBD_ClassTypeDef *pclass) {
    pdev->pClass = pclass;
    return USBD_OK;
}

USBD_StatusTypeDef USBD_Start(USBD_HandleTypeDef *pdev) {
    // Start the low level driver
    USBD_LL_Start(pdev);

    return USBD_OK;
}

USBD_StatusTypeDef USBD_Stop(USBD_HandleTypeDef *pdev) {
    // Free Class Resources
    if (pdev->pClass != NULL) {
        pdev->pClass->DeInit(pdev, pdev->dev_config);
    }

    // Stop the low level driver
    USBD_LL_Stop(pdev);

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_SetupStage(USBD_HandleTypeDef *pdev, uint8_t *psetup) {
    USBD_ParseSetupRequest(&pdev->request, psetup);

    pdev->ep0_state = 0x00;  // USBD_EP0_SETUP
    pdev->ep0_data_len = pdev->request.wLength;

    switch (pdev->request.bmRequest & 0x1F) {
        case 0x00:  // USB_REQ_RECIPIENT_DEVICE
            USBD_StdDevReq(pdev, &pdev->request);
            break;

        case 0x01:  // USB_REQ_RECIPIENT_INTERFACE
            USBD_StdItfReq(pdev, &pdev->request);
            break;

        case 0x02:  // USB_REQ_RECIPIENT_ENDPOINT
            USBD_StdEPReq(pdev, &pdev->request);
            break;

        default:
            USBD_LL_StallEP(pdev, pdev->request.bmRequest & 0x80);
            break;
    }

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_DataOutStage(USBD_HandleTypeDef *pdev, uint8_t epnum, uint8_t *pdata) {
    if (epnum == 0) {
        if (pdev->ep0_state == 0x02) {  // USBD_EP0_DATA_OUT
            if (pdev->ep_out[0].rem_length > pdev->ep_out[0].maxpacket) {
                pdev->ep_out[0].rem_length -= pdev->ep_out[0].maxpacket;

                USBD_CtlContinueRx(pdev, pdata, (uint16_t)(pdev->ep_out[0].rem_length));
            } else {
                if ((pdev->pClass->EP0_RxReady != NULL) &&
                    (pdev->dev_state == USBD_STATE_CONFIGURED)) {
                    pdev->pClass->EP0_RxReady(pdev);
                }
                USBD_CtlSendStatus(pdev);
            }
        }
    } else if ((pdev->pClass->DataOut != NULL) &&
               (pdev->dev_state == USBD_STATE_CONFIGURED)) {
        pdev->pClass->DataOut(pdev, epnum);
    }

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_DataInStage(USBD_HandleTypeDef *pdev, uint8_t epnum, uint8_t *pdata) {
    if (epnum == 0) {
        if (pdev->ep0_state == 0x01) {  // USBD_EP0_DATA_IN
            if (pdev->ep_in[0].rem_length > pdev->ep_in[0].maxpacket) {
                pdev->ep_in[0].rem_length -= pdev->ep_in[0].maxpacket;

                USBD_CtlContinueSendData(pdev, pdata, pdev->ep_in[0].rem_length);

                USBD_LL_PrepareReceive(pdev, 0, NULL, 0);
            } else {
                if ((pdev->pClass->EP0_TxSent != NULL) &&
                    (pdev->dev_state == USBD_STATE_CONFIGURED)) {
                    pdev->pClass->EP0_TxSent(pdev);
                }
                USBD_CtlReceiveStatus(pdev);
            }
        }
    } else if ((pdev->pClass->DataIn != NULL) &&
               (pdev->dev_state == USBD_STATE_CONFIGURED)) {
        pdev->pClass->DataIn(pdev, epnum);
    }

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Reset(USBD_HandleTypeDef *pdev) {
    // Open EP0 OUT
    USBD_LL_OpenEP(pdev, 0x00, 0x00, USB_MAX_EP0_SIZE);
    pdev->ep_out[0].maxpacket = USB_MAX_EP0_SIZE;

    // Open EP0 IN
    USBD_LL_OpenEP(pdev, 0x80, 0x00, USB_MAX_EP0_SIZE);
    pdev->ep_in[0].maxpacket = USB_MAX_EP0_SIZE;

    // Set Default State
    pdev->dev_state = USBD_STATE_DEFAULT;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Suspend(USBD_HandleTypeDef *pdev) {
    pdev->dev_old_state = pdev->dev_state;
    pdev->dev_state = USBD_STATE_SUSPENDED;
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Resume(USBD_HandleTypeDef *pdev) {
    pdev->dev_state = pdev->dev_old_state;
    return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_SOF(USBD_HandleTypeDef *pdev) {
    if (pdev->dev_state == USBD_STATE_CONFIGURED) {
        if (pdev->pClass->SOF != NULL) {
            pdev->pClass->SOF(pdev);
        }
    }
    return USBD_OK;
}
