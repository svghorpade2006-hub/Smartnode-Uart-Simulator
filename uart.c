#include <stdio.h>
#include "smartnode.h"

void uart_init(uart_device_t *dev, const char *name, uint32_t baud) {
    dev->head = 0;
    dev->tail = 0;
    dev->count = 0;
    dev->baud_rate = baud;
    dev->device_name = name;
    printf("[UART INIT] %s initialized at %u baud\n", name, baud);
}

uint8_t compute_parity(uint8_t data) {
    uint8_t count = 0;
    for (int i = 0; i < 8; i++) {
        if (data & (1 << i)) {
            count++;
        }
    }
    return (count % 2 == 0) ? 0 : 1;
}

int uart_transmit(uart_device_t *tx_dev, uart_device_t *rx_dev, uint8_t data) {
    if (rx_dev->count >= UART_BUFFER_SIZE) {
        printf("[ERROR] %s: RX buffer full, frame dropped (overrun)\n", rx_dev->device_name);
        return -1;
    }

    uart_frame_t frame;
    frame.start_bit = 0;
    frame.data = data;
    frame.parity_bit = compute_parity(data);
    frame.stop_bit = 1;

    rx_dev->buffer[rx_dev->head] = frame;
    rx_dev->head = (rx_dev->head + 1) % UART_BUFFER_SIZE;
    rx_dev->count++;

    printf("[TX] %s -> %s : data=%u parity=%d\n",
           tx_dev->device_name, rx_dev->device_name, data, frame.parity_bit);

    return 0;
}

int uart_receive(uart_device_t *dev, uint8_t *out_data) {
    if (dev->count == 0) {
        printf("[ERROR] %s: RX buffer empty, nothing to read\n", dev->device_name);
        return -1;
    }

    uart_frame_t frame = dev->buffer[dev->tail];
    dev->tail = (dev->tail + 1) % UART_BUFFER_SIZE;
    dev->count--;

    uint8_t expected_parity = compute_parity(frame.data);
    if (expected_parity != frame.parity_bit) {
        printf("[ERROR] %s: Parity check failed! data=%u\n", dev->device_name, frame.data);
        return -2;
    }

    *out_data = frame.data;
    printf("[RX] %s received: %u (parity OK)\n", dev->device_name, frame.data);
    return 0;
}

void uart_print_status(uart_device_t *dev) {
    printf("[STATUS] %s: %d frame(s) in buffer, baud=%u\n",
           dev->device_name, dev->count, dev->baud_rate);
}
