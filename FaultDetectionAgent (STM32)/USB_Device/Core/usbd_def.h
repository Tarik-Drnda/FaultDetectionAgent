/**
  ******************************************************************************
  * @file    usbd_def.h
  * @brief   USB Device definitions - UNIFIED VERSION
  ******************************************************************************
  */
#ifndef __USBD_DEF_H
#define __USBD_DEF_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* USB Configuration - CDC requires 2 interfaces */
#define USBD_MAX_NUM_INTERFACES     2
#define USBD_MAX_NUM_CONFIGURATION  1
#define USB_MAX_EP0_SIZE            64
#define USBD_MAX_STR_DESC_SIZ       0x100
#define USBD_SUPPORT_USER_STRING    0
#define USBD_SELF_POWERED           1
#define USBD_DEBUG_LEVEL            0

/* USB Descriptor Types */
#define USB_DESC_TYPE_DEVICE                    0x01
#define USB_DESC_TYPE_CONFIGURATION             0x02
#define USB_DESC_TYPE_STRING                    0x03
#define USB_DESC_TYPE_INTERFACE                 0x04
#define USB_DESC_TYPE_ENDPOINT                  0x05
#define USB_DESC_TYPE_DEVICE_QUALIFIER          0x06
#define USB_DESC_TYPE_OTHER_SPEED_CONFIGURATION 0x07
#define USB_DESC_TYPE_BOS                       0x0F

/* USB Request Types */
#define USB_REQ_TYPE_STANDARD       0x00
#define USB_REQ_TYPE_CLASS          0x20
#define USB_REQ_TYPE_VENDOR         0x40
#define USB_REQ_TYPE_MASK           0x60

#define USB_REQ_RECIPIENT_DEVICE    0x00
#define USB_REQ_RECIPIENT_INTERFACE 0x01
#define USB_REQ_RECIPIENT_ENDPOINT  0x02
#define USB_REQ_RECIPIENT_MASK      0x1F

/* USB Standard Requests */
#define USB_REQ_GET_STATUS          0x00
#define USB_REQ_CLEAR_FEATURE       0x01
#define USB_REQ_SET_FEATURE         0x03
#define USB_REQ_SET_ADDRESS         0x05
#define USB_REQ_GET_DESCRIPTOR      0x06
#define USB_REQ_SET_DESCRIPTOR      0x07
#define USB_REQ_GET_CONFIGURATION   0x08
#define USB_REQ_SET_CONFIGURATION   0x09
#define USB_REQ_GET_INTERFACE       0x0A
#define USB_REQ_SET_INTERFACE       0x0B

/* USB Features */
#define USB_LEN_DEV_QUALIFIER_DESC  0x0A
#define USB_FEATURE_EP_HALT         0
#define USB_FEATURE_REMOTE_WAKEUP   1
#define USB_FEATURE_TEST_MODE       2

/* Endpoint Types */
#define USBD_EP_TYPE_CTRL           0x00
#define USBD_EP_TYPE_ISOC           0x01
#define USBD_EP_TYPE_BULK           0x02
#define USBD_EP_TYPE_INTR           0x03

/* USB Device States */
typedef enum {
    USBD_STATE_DEFAULT = 1,
    USBD_STATE_ADDRESSED,
    USBD_STATE_CONFIGURED,
    USBD_STATE_SUSPENDED
} USBD_StateTypeDef;

/* EP0 States */
typedef enum {
    USBD_EP0_IDLE = 0,
    USBD_EP0_SETUP,
    USBD_EP0_DATA_IN,
    USBD_EP0_DATA_OUT,
    USBD_EP0_STATUS_IN,
    USBD_EP0_STATUS_OUT,
    USBD_EP0_STALL
} USBD_EP0_StateTypeDef;

/* USB Status */
typedef enum {
    USBD_OK = 0,
    USBD_BUSY,
    USBD_FAIL
} USBD_StatusTypeDef;

/* USB Setup Request */
typedef struct {
    uint8_t   bmRequest;
    uint8_t   bRequest;
    uint16_t  wValue;
    uint16_t  wIndex;
    uint16_t  wLength;
} USBD_SetupReqTypedef;

/* Endpoint Structure */
typedef struct {
    uint8_t   num;
    uint8_t   is_in;
    uint8_t   is_stall;
    uint8_t   type;
    uint8_t   is_used;
    uint16_t  maxpacket;
    uint16_t  total_length;
    uint16_t  rem_length;
    uint8_t   *xfer_buff;
    uint32_t  xfer_len;
    uint32_t  xfer_count;
} USBD_EndpointTypeDef;

/* Forward declaration */
typedef struct _USBD_HandleTypeDef USBD_HandleTypeDef;

/* USB Class callbacks */
typedef struct {
    uint8_t (*Init)(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
    uint8_t (*DeInit)(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
    uint8_t (*Setup)(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
    uint8_t (*EP0_TxSent)(USBD_HandleTypeDef *pdev);
    uint8_t (*EP0_RxReady)(USBD_HandleTypeDef *pdev);
    uint8_t (*DataIn)(USBD_HandleTypeDef *pdev, uint8_t epnum);
    uint8_t (*DataOut)(USBD_HandleTypeDef *pdev, uint8_t epnum);
    uint8_t (*SOF)(USBD_HandleTypeDef *pdev);
    uint8_t *(*GetHSConfigDescriptor)(uint16_t *length);
    uint8_t *(*GetFSConfigDescriptor)(uint16_t *length);
    uint8_t *(*GetOtherSpeedConfigDescriptor)(uint16_t *length);
    uint8_t *(*GetDeviceQualifierDescriptor)(uint16_t *length);
} USBD_ClassTypeDef;

/* USB Descriptor callbacks */
typedef struct {
    uint8_t *(*GetDeviceDescriptor)(USBD_StateTypeDef speed, uint16_t *length);
    uint8_t *(*GetLangIDStrDescriptor)(USBD_StateTypeDef speed, uint16_t *length);
    uint8_t *(*GetManufacturerStrDescriptor)(USBD_StateTypeDef speed, uint16_t *length);
    uint8_t *(*GetProductStrDescriptor)(USBD_StateTypeDef speed, uint16_t *length);
    uint8_t *(*GetSerialStrDescriptor)(USBD_StateTypeDef speed, uint16_t *length);
    uint8_t *(*GetConfigurationStrDescriptor)(USBD_StateTypeDef speed, uint16_t *length);
    uint8_t *(*GetInterfaceStrDescriptor)(USBD_StateTypeDef speed, uint16_t *length);
} USBD_DescriptorsTypeDef;

/* USB Device Handle - UNIFIED definition */
struct _USBD_HandleTypeDef {
    uint8_t                 id;
    uint32_t                dev_config;
    uint32_t                dev_default_config;
    uint32_t                dev_config_status;
    USBD_StateTypeDef       dev_state;
    USBD_StateTypeDef       dev_old_state;
    uint8_t                 dev_address;
    uint32_t                dev_connection_status;
    uint32_t                dev_test_mode;
    uint32_t                dev_remote_wakeup;
    uint8_t                 ep0_state;
    uint32_t                ep0_data_len;
    uint8_t                 ep0_txSent;
    
    USBD_EndpointTypeDef    ep_in[8];
    USBD_EndpointTypeDef    ep_out[8];
    
    USBD_SetupReqTypedef    request;
    USBD_DescriptorsTypeDef *pDesc;
    USBD_ClassTypeDef       *pClass;
    void                    *pClassData;
    void                    *pUserData;
    void                    *pData;  /* PCD handle */
};

/* Macros */
#define SWAPBYTE(addr)       (((uint16_t)(*((uint8_t *)(addr)))) + \
                             (((uint16_t)(*(((uint8_t *)(addr)) + 1))) << 8))

#define LOBYTE(x)  ((uint8_t)((x) & 0x00FF))
#define HIBYTE(x)  ((uint8_t)(((x) & 0xFF00) >> 8))

#define MIN(a, b)  (((a) < (b)) ? (a) : (b))
#define MAX(a, b)  (((a) > (b)) ? (a) : (b))

#ifndef __IO
#define __IO volatile
#endif

#ifndef UNUSED
#define UNUSED(X) (void)X
#endif

#endif /* __USBD_DEF_H */
