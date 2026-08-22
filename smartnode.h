#ifndef SMARTNODE_H
#define SMARTNODE_H

#include <stdint.h>

#define MAX_NODES        3
#define NAME_LEN         20

typedef enum {
    STATE_IDLE,
    STATE_ACTIVE,
    STATE_ALERT,
    STATE_ERROR
} node_state_t;

typedef enum {
    SENSOR_TEMPERATURE,
    SENSOR_HUMIDITY,
    SENSOR_MOTION
} sensor_type_t;

typedef struct {
    uint8_t node_id;
    char name[NAME_LEN];
    sensor_type_t type;
    node_state_t state;
    float current_reading;
    float threshold_high;
    int reading_count;
} sensor_node_t;

void node_init(sensor_node_t *node, uint8_t id, const char *name,
                sensor_type_t type, float threshold_high);
float simulate_sensor_reading(sensor_type_t type);
void node_update(sensor_node_t *node);
const char* state_to_string(node_state_t state);
const char* type_to_string(sensor_type_t type);
void node_print_status(sensor_node_t *node);

#define UART_BUFFER_SIZE   16

typedef struct {
    uint8_t start_bit;
    uint8_t data;
    uint8_t parity_bit;
    uint8_t stop_bit;
} uart_frame_t;

typedef struct {
    uart_frame_t buffer[UART_BUFFER_SIZE];
    int head;
    int tail;
    int count;
    uint32_t baud_rate;
    const char *device_name;
} uart_device_t;

void uart_init(uart_device_t *dev, const char *name, uint32_t baud);
uint8_t compute_parity(uint8_t data);
int uart_transmit(uart_device_t *tx_dev, uart_device_t *rx_dev, uint8_t data);
int uart_receive(uart_device_t *dev, uint8_t *out_data);
void uart_print_status(uart_device_t *dev);

#endif
