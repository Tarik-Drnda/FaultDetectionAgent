#include "usbd_cdc.h"
#include "../Core/usbd_ctlreq.h"

static uint8_t USBD_CDC_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_CDC_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_CDC_Setup(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static uint8_t USBD_CDC_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t USBD_CDC_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t USBD_CDC_EP0_RxReady(USBD_HandleTypeDef *pdev);

static uint8_t *USBD_CDC_GetFSCfgDesc(uint16_t *length);
static uint8_t *USBD_CDC_GetDeviceQualifierDescriptor(uint16_t *length);

USBD_ClassTypeDef USBD_CDC = {
    USBD_CDC_Init,
    USBD_CDC_DeInit,
    USBD_CDC_Setup,
    NULL,  // EP0_TxSent
    USBD_CDC_EP0_RxReady,
    USBD_CDC_DataIn,
    USBD_CDC_DataOut,
    NULL,  // SOF
    USBD_CDC_GetFSCfgDesc,   // GetHSConfigDescriptor
    USBD_CDC_GetFSCfgDesc,   // GetFSConfigDescriptor
    USBD_CDC_GetFSCfgDesc,   // GetOtherSpeedConfigDescriptor
    USBD_CDC_GetDeviceQualifierDescriptor,
};

// USB CDC device Configuration Descriptor
__ALIGN_BEGIN static uint8_t USBD_CDC_CfgFSDesc[67] __ALIGN_END = {
    // Configuration Descriptor
    0x09,   // bLength
    0x02,   // bDescriptorType
    67,     // wTotalLength
    0x00,
    0x02,   // bNumInterfaces
    0x01,   // bConfigurationValue
    0x00,   // iConfiguration
    0xC0,   // bmAttributes
    0x32,   // bMaxPower

    // Interface Descriptor
    0x09,   // bLength
    0x04,   // bDescriptorType (Interface)
    0x00,   // bInterfaceNumber
    0x00,   // bAlternateSetting
    0x01,   // bNumEndpoints
    0x02,   // bInterfaceClass (CDC)
    0x02,   // bInterfaceSubClass
    0x01,   // bInterfaceProtocol
    0x00,   // iInterface

    // Header Functional Descriptor
    0x05,   // bLength
    0x24,   // bDescriptorType (CS_INTERFACE)
    0x00,   // bDescriptorSubtype (Header Functional)
    0x10,   // bcdCDC
    0x01,

    // Call Management Functional Descriptor
    0x05,   // bLength
    0x24,   // bDescriptorType (CS_INTERFACE)
    0x01,   // bDescriptorSubtype (Call Management)
    0x00,   // bmCapabilities
    0x01,   // bDataInterface

    // ACM Functional Descriptor
    0x04,   // bLength
    0x24,   // bDescriptorType (CS_INTERFACE)
    0x02,   // bDescriptorSubtype (ACM)
    0x02,   // bmCapabilities

    // Union Functional Descriptor
    0x05,   // bLength
    0x24,   // bDescriptorType (CS_INTERFACE)
    0x06,   // bDescriptorSubtype (Union)
    0x00,   // bMasterInterface
    0x01,   // bSlaveInterface0

    // Endpoint 2 IN Descriptor
    0x07,   // bLength
    0x05,   // bDescriptorType (Endpoint)
    CDC_CMD_EP,  // bEndpointAddress
    0x03,   // bmAttributes (Interrupt)
    CDC_CMD_PACKET_SIZE,  // wMaxPacketSize
    0x00,
    CDC_FS_BINTERVAL,  // bInterval

    // Data class interface descriptor
    0x09,   // bLength
    0x04,   // bDescriptorType (Interface)
    0x01,   // bInterfaceNumber
    0x00,   // bAlternateSetting
    0x02,   // bNumEndpoints
    0x0A,   // bInterfaceClass (CDC Data)
    0x00,   // bInterfaceSubClass
    0x00,   // bInterfaceProtocol
    0x00,   // iInterface

    // Endpoint OUT Descriptor
    0x07,   // bLength
    0x05,   // bDescriptorType (Endpoint)
    CDC_OUT_EP,  // bEndpointAddress
    0x02,   // bmAttributes (Bulk)
    CDC_DATA_FS_MAX_PACKET_SIZE,  // wMaxPacketSize
    0x00,
    0x00,   // bInterval

    // Endpoint IN Descriptor
    0x07,   // bLength
    0x05,   // bDescriptorType (Endpoint)
    CDC_IN_EP,  // bEndpointAddress
    0x02,   // bmAttributes (Bulk)
    CDC_DATA_FS_MAX_PACKET_SIZE,  // wMaxPacketSize
    0x00,
    0x00    // bInterval
};

static uint8_t USBD_CDC_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx) {
    USBD_CDC_HandleTypeDef *hcdc;

    // Open EP IN
    USBD_LL_OpenEP(pdev, CDC_IN_EP, 0x02, CDC_DATA_FS_MAX_PACKET_SIZE);
    pdev->ep_in[CDC_IN_EP & 0xFU].is_used = 1;

    // Open EP OUT
    USBD_LL_OpenEP(pdev, CDC_OUT_EP, 0x02, CDC_DATA_FS_MAX_PACKET_SIZE);
    pdev->ep_out[CDC_OUT_EP & 0xFU].is_used = 1;

    // Open Command IN EP
    USBD_LL_OpenEP(pdev, CDC_CMD_EP, 0x03, CDC_CMD_PACKET_SIZE);
    pdev->ep_in[CDC_CMD_EP & 0xFU].is_used = 1;

    pdev->pClassData = USBD_malloc(sizeof(USBD_CDC_HandleTypeDef));

    if (pdev->pClassData == NULL) {
        return USBD_FAIL;
    }

    hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    // Init physical Interface components
    ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Init();

    // Init Xfer states
    hcdc->TxState = 0;
    hcdc->RxState = 0;

    // Prepare Out endpoint to receive next packet
    USBD_LL_PrepareReceive(pdev, CDC_OUT_EP, hcdc->RxBuffer, CDC_DATA_FS_MAX_PACKET_SIZE);

    return USBD_OK;
}

static uint8_t USBD_CDC_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx) {
    // Close EP IN
    USBD_LL_CloseEP(pdev, CDC_IN_EP);
    pdev->ep_in[CDC_IN_EP & 0xFU].is_used = 0;

    // Close EP OUT
    USBD_LL_CloseEP(pdev, CDC_OUT_EP);
    pdev->ep_out[CDC_OUT_EP & 0xFU].is_used = 0;

    // Close Command IN EP
    USBD_LL_CloseEP(pdev, CDC_CMD_EP);
    pdev->ep_in[CDC_CMD_EP & 0xFU].is_used = 0;

    // DeInit physical Interface components
    if (pdev->pClassData != NULL) {
        ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->DeInit();
        USBD_free(pdev->pClassData);
        pdev->pClassData = NULL;
    }

    return USBD_OK;
}

static uint8_t USBD_CDC_Setup(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;
    static uint8_t ifalt = 0;

    switch (req->bmRequest & USB_REQ_TYPE_MASK) {
        case USB_REQ_TYPE_CLASS:
            if (req->wLength) {
                if (req->bmRequest & 0x80) {
                    ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(req->bRequest,
                                                                       (uint8_t *)hcdc->data,
                                                                       req->wLength);
                    USBD_CtlSendData(pdev, (uint8_t *)hcdc->data, req->wLength);
                } else {
                    hcdc->CmdOpCode = req->bRequest;
                    hcdc->CmdLength = req->wLength;
                    USBD_CtlPrepareRx(pdev, (uint8_t *)hcdc->data, req->wLength);
                }
            } else {
                ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(req->bRequest,
                                                                   (uint8_t *)req,
                                                                   0);
            }
            break;

        case USB_REQ_TYPE_STANDARD:
            switch (req->bRequest) {
                case USB_REQ_GET_INTERFACE:
                    USBD_CtlSendData(pdev, &ifalt, 1);
                    break;
                case USB_REQ_SET_INTERFACE:
                    break;
            }
            break;

        default:
            break;
    }

    return USBD_OK;
}

static uint8_t USBD_CDC_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    if (pdev->pClassData != NULL) {
        if ((pdev->ep_in[epnum].total_length > 0) &&
            ((pdev->ep_in[epnum].total_length % hcdc->TxLength) == 0)) {
            pdev->ep_in[epnum].total_length = 0;
            USBD_LL_Transmit(pdev, epnum, NULL, 0);
        } else {
            hcdc->TxState = 0;
        }
        return USBD_OK;
    }

    return USBD_FAIL;
}

static uint8_t USBD_CDC_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    // Get the received data length
    hcdc->RxLength = USBD_LL_GetRxDataSize(pdev, epnum);

    // USB data will be immediately processed
    ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Receive(hcdc->RxBuffer, &hcdc->RxLength);

    return USBD_OK;
}

static uint8_t USBD_CDC_EP0_RxReady(USBD_HandleTypeDef *pdev) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    if ((pdev->pUserData != NULL) && (hcdc->CmdOpCode != 0xFF)) {
        ((USBD_CDC_ItfTypeDef *)pdev->pUserData)->Control(hcdc->CmdOpCode,
                                                           (uint8_t *)hcdc->data,
                                                           hcdc->CmdLength);
        hcdc->CmdOpCode = 0xFF;
    }

    return USBD_OK;
}

static uint8_t *USBD_CDC_GetFSCfgDesc(uint16_t *length) {
    *length = sizeof(USBD_CDC_CfgFSDesc);
    return USBD_CDC_CfgFSDesc;
}

static uint8_t *USBD_CDC_GetDeviceQualifierDescriptor(uint16_t *length) {
    static uint8_t USBD_CDC_DeviceQualifierDesc[USB_LEN_DEV_QUALIFIER_DESC] = {
        USB_LEN_DEV_QUALIFIER_DESC,
        USB_DESC_TYPE_DEVICE_QUALIFIER,
        0x00, 0x02,
        0x00, 0x00, 0x00,
        0x40, 0x01, 0x00
    };
    *length = sizeof(USBD_CDC_DeviceQualifierDesc);
    return USBD_CDC_DeviceQualifierDesc;
}

uint8_t USBD_CDC_RegisterInterface(USBD_HandleTypeDef *pdev, USBD_CDC_ItfTypeDef *fops) {
    if (fops != NULL) {
        pdev->pUserData = fops;
    }
    return USBD_OK;
}

uint8_t USBD_CDC_SetTxBuffer(USBD_HandleTypeDef *pdev, uint8_t *pbuff, uint16_t length) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    hcdc->TxBuffer = pbuff;
    hcdc->TxLength = length;

    return USBD_OK;
}

uint8_t USBD_CDC_SetRxBuffer(USBD_HandleTypeDef *pdev, uint8_t *pbuff) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    hcdc->RxBuffer = pbuff;

    return USBD_OK;
}

uint8_t USBD_CDC_TransmitPacket(USBD_HandleTypeDef *pdev) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    if (pdev->pClassData != NULL) {
        if (hcdc->TxState == 0) {
            hcdc->TxState = 1;
            pdev->ep_in[CDC_IN_EP & 0xFU].total_length = hcdc->TxLength;
            USBD_LL_Transmit(pdev, CDC_IN_EP, hcdc->TxBuffer, hcdc->TxLength);
            return USBD_OK;
        }
        return USBD_BUSY;
    }
    return USBD_FAIL;
}

uint8_t USBD_CDC_ReceivePacket(USBD_HandleTypeDef *pdev) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)pdev->pClassData;

    // Suspend or Resume USB Out process
    if (pdev->pClassData != NULL) {
        USBD_LL_PrepareReceive(pdev, CDC_OUT_EP, hcdc->RxBuffer, CDC_DATA_FS_MAX_PACKET_SIZE);
        return USBD_OK;
    }
    return USBD_FAIL;
}
