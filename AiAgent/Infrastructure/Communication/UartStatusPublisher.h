#ifndef UART_STATUS_PUBLISHER_H
#define UART_STATUS_PUBLISHER_H

#include "../../Runner/FaultTickResult.h"

void UartStatusPublisher_Init(void);
void UartStatusPublisher_Publish(const FaultTickResult* result);

#endif /* UART_STATUS_PUBLISHER_H */
