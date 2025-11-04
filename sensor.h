/*
 * sensor.h
 *
 * A simple modular sensor data queue (linked list) that stores
 * timestamped sensor readings and provides efficient average computation
 * and purging by time window or fixed queue size.
 */
#ifndef SENSOR_H
#define SENSOR_H

#include <time.h>
#include <stddef.h>

typedef struct SensorNode {
    double value;
    time_t timestamp; /* seconds since epoch */
    struct SensorNode* next;
} SensorNode;

typedef struct {
    SensorNode* head;
    SensorNode* tail;
    size_t size;
    double sum; /* running sum to compute average in O(1) */
} SensorQueue;

/* Create and destroy */
SensorQueue* sensor_queue_create(void);
void sensor_queue_destroy(SensorQueue* q);

/* Enqueue a reading. If timestamp==0, current time is used. Returns 0 on success, -1 on alloc failure */
int sensor_enqueue(SensorQueue* q, double value, time_t timestamp);

/* Purge (dequeue) readings older than `window_seconds` from now. Returns number of items removed. */
size_t sensor_purge_older_than(SensorQueue* q, time_t window_seconds);

/* Purge oldest readings until queue size <= max_size. Returns number of items removed. */
size_t sensor_purge_to_size(SensorQueue* q, size_t max_size);

/* Get the average of current readings. Returns NAN if queue empty. */
double sensor_get_average(const SensorQueue* q);

/* Utility: get size */
size_t sensor_queue_size(const SensorQueue* q);

#endif /* SENSOR_H */
