/**
  ******************************************************************************
  * @file    usbd_conf.h
  * @brief   USB Device configuration - relies on usbd_def.h for types
  ******************************************************************************
  */
#ifndef __USBD_CONF_H
#define __USBD_CONF_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../AiAgent/Infrastructure/Boot/stm32f1xx.h"

/* Memory management macros */
#define USBD_malloc               malloc
#define USBD_free                 free
#define USBD_memset               memset
#define USBD_memcpy               memcpy

/* DEBUG macros */
#if (USBD_DEBUG_LEVEL > 0)
#define USBD_UsrLog(...)   printf(__VA_ARGS__); printf("\n");
#else
#define USBD_UsrLog(...)
#endif

#if (USBD_DEBUG_LEVEL > 1)
#define USBD_ErrLog(...)   printf("ERROR: "); printf(__VA_ARGS__); printf("\n");
#else
#define USBD_ErrLog(...)
#endif

#if (USBD_DEBUG_LEVEL > 2)
#define USBD_DbgLog(...)   printf("DEBUG: "); printf(__VA_ARGS__); printf("\n");
#else
#define USBD_DbgLog(...)
#endif

/* Alignment macros */
#if defined (__GNUC__)
  #ifndef __ALIGN_END
    #define __ALIGN_END    __attribute__ ((aligned (4)))
  #endif
  #ifndef __ALIGN_BEGIN
    #define __ALIGN_BEGIN
  #endif
#else
  #ifndef __ALIGN_END
    #define __ALIGN_END
  #endif
  #ifndef __ALIGN_BEGIN
    #if defined   (__CC_ARM)
      #define __ALIGN_BEGIN    __align(4)
    #elif defined (__ICCARM__)
      #define __ALIGN_BEGIN
    #endif
  #endif
#endif

#endif /* __USBD_CONF_H */
