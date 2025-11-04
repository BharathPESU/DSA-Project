/*
 * sensor.c
 * Implementation of the SensorQueue declared in sensor.h
 */
#include "sensor.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>

SensorQueue* sensor_queue_create(void) {
    SensorQueue* q = (SensorQueue*)malloc(sizeof(SensorQueue));
    if (!q) return NULL;
    q->head = q->tail = NULL;
    q->size = 0;
    q->sum = 0.0;
    return q;
}

void sensor_queue_destroy(SensorQueue* q) {
    if (!q) return;
    SensorNode* cur = q->head;
    while (cur) {
        SensorNode* next = cur->next;
        free(cur);
        cur = next;
    }
    free(q);
}

int sensor_enqueue(SensorQueue* q, double value, time_t timestamp) {
    if (!q) return -1;
    SensorNode* node = (SensorNode*)malloc(sizeof(SensorNode));
    if (!node) return -1;
    if (timestamp == 0) timestamp = time(NULL);
    node->value = value;
    node->timestamp = timestamp;
    node->next = NULL;

    if (q->tail) {
        q->tail->next = node;
    } else {
        q->head = node;
    }
    q->tail = node;
    q->size += 1;
    q->sum += value;
    return 0;
}

static void sensor_dequeue_one(SensorQueue* q) {
    if (!q || !q->head) return;
    SensorNode* n = q->head;
    q->head = n->next;
    if (q->head == NULL) q->tail = NULL;
    q->size -= 1;
    q->sum -= n->value;
    free(n);
}

size_t sensor_purge_older_than(SensorQueue* q, time_t window_seconds) {
    if (!q) return 0;
    time_t now = time(NULL);
    size_t removed = 0;
    while (q->head) {
        time_t age = now - q->head->timestamp;
        if (age > window_seconds) {
            sensor_dequeue_one(q);
            removed++;
        } else {
            break;
        }
    }
    return removed;
}

size_t sensor_purge_to_size(SensorQueue* q, size_t max_size) {
    if (!q) return 0;
    size_t removed = 0;
    while (q->size > max_size) {
        sensor_dequeue_one(q);
        removed++;
    }
    return removed;
}

double sensor_get_average(const SensorQueue* q) {
    if (!q || q->size == 0) return NAN;
    return q->sum / (double)q->size;
}

size_t sensor_queue_size(const SensorQueue* q) {
    return q ? q->size : 0;
}
