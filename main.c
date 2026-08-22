#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "smartnode.h"

int main(void) {
    srand(time(NULL));

    printf("=== SmartNode IoT Simulator with UART Communication ===\n\n");

    sensor_node_t nodes[MAX_NODES];
    node_init(&nodes[0], 1, "TempSensor-A",     SENSOR_TEMPERATURE, 40.0f);
    node_init(&nodes[1], 2, "HumiditySensor-B", SENSOR_HUMIDITY,    80.0f);
    node_init(&nodes[2], 3, "MotionSensor-C",   SENSOR_MOTION,      0.5f);
    printf("\n");

    uart_device_t sensor_uart;
    uart_device_t gateway_uart;
    uart_init(&sensor_uart, "SensorUART", 9600);
    uart_init(&gateway_uart, "GatewayUART", 9600);
    printf("\n");

    int cycles = 3;
    for (int cycle = 1; cycle <= cycles; cycle++) {
        printf("-- Cycle %d --\n", cycle);
        for (int i = 0; i < MAX_NODES; i++) {
            node_update(&nodes[i]);
            uint8_t byte_value = (uint8_t)nodes[i].current_reading;
            uart_transmit(&sensor_uart, &gateway_uart, byte_value);
        }
        printf("\n");
    }

    printf("-- Gateway processing received data --\n");
    uart_print_status(&gateway_uart);
    uint8_t received;
    while (uart_receive(&gateway_uart, &received) == 0) {
    }
    printf("\n");

    printf("-- Simulating a corrupted transmission --\n");
    uart_transmit(&sensor_uart, &gateway_uart, 42);
    int corrupt_idx = (gateway_uart.head - 1 + UART_BUFFER_SIZE) % UART_BUFFER_SIZE;
    gateway_uart.buffer[corrupt_idx].parity_bit ^= 1;
    uart_receive(&gateway_uart, &received);
    printf("\n");

    printf("-- Final Sensor Node Status --\n");
    for (int i = 0; i < MAX_NODES; i++) {
        node_print_status(&nodes[i]);
    }

    printf("\n=== Simulation Complete ===\n");
    return 0;
}
