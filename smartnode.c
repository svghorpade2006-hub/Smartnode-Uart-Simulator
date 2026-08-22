#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "smartnode.h"

void node_init(sensor_node_t *node, uint8_t id, const char *name,
                sensor_type_t type, float threshold_high) {
    node->node_id = id;
    strncpy(node->name, name, NAME_LEN - 1);
    node->name[NAME_LEN - 1] = '\0';
    node->type = type;
    node->state = STATE_IDLE;
    node->current_reading = 0.0f;
    node->threshold_high = threshold_high;
    node->reading_count = 0;

    printf("[INIT] Node %d (%s) initialized as %s sensor, threshold=%.1f\n",
           node->node_id, node->name, type_to_string(type), threshold_high);
}

float simulate_sensor_reading(sensor_type_t type) {
    switch (type) {
        case SENSOR_TEMPERATURE:
            return 20.0f + ((float)rand() / RAND_MAX) * 25.0f;
        case SENSOR_HUMIDITY:
            return 30.0f + ((float)rand() / RAND_MAX) * 60.0f;
        case SENSOR_MOTION:
            return (rand() % 2 == 0) ? 0.0f : 1.0f;
        default:
            return 0.0f;
    }
}

void node_update(sensor_node_t *node) {
    node->current_reading = simulate_sensor_reading(node->type);
    node->reading_count++;

    if (node->current_reading >= node->threshold_high) {
        node->state = STATE_ALERT;
    } else {
        node->state = STATE_ACTIVE;
    }

    printf("[READ] Node %d (%s): reading=%.2f -> state=%s\n",
           node->node_id, node->name, node->current_reading,
           state_to_string(node->state));
}

const char* state_to_string(node_state_t state) {
    switch (state) {
        case STATE_IDLE:   return "IDLE";
        case STATE_ACTIVE: return "ACTIVE";
        case STATE_ALERT:  return "ALERT";
        case STATE_ERROR:  return "ERROR";
        default:           return "UNKNOWN";
    }
}

const char* type_to_string(sensor_type_t type) {
    switch (type) {
        case SENSOR_TEMPERATURE: return "Temperature";
        case SENSOR_HUMIDITY:    return "Humidity";
        case SENSOR_MOTION:      return "Motion";
        default:                 return "Unknown";
    }
}

void node_print_status(sensor_node_t *node) {
    printf("[STATUS] Node %d (%s) | Type=%s | State=%s | Last Reading=%.2f | Total Readings=%d\n",
           node->node_id, node->name, type_to_string(node->type),
           state_to_string(node->state), node->current_reading, node->reading_count);
}
