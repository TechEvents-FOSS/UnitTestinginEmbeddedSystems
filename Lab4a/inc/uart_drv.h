#ifndef UART_DRV_H
#define UART_DRV_H

#include <stdint.h>

/**
 * @brief Send data over UART.
 *
 * Transmits a data buffer over UART.
 *
 * @param data Pointer to transmit buffer.
 * @param length Number of bytes to transmit.
 */
void uart_send(
    uint8_t *data,
    uint16_t length);

#endif /* UART_DRV_H */