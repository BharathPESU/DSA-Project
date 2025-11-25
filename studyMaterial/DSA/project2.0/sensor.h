/*
 * sensor.h
 * Header file for Sensor Data Logger using Priority Queue
 * Priority based on date and time format (DD/MM/YYYY HH:MM)
 * 
 * Team Members: 3 Students
 * Data Structure: Priority Queue (Min-Heap based on date-time)
 */

#ifndef SENSOR_H
#define SENSOR_H

#include <stddef.h>

/* ⭐ CHANGED: DateTime structure with date and time (DD/MM/YYYY HH:MM) */
typedef struct {
    int day;        /* 1 to 31 */
    int month;      /* 1 to 12 */
    int year;       /* e.g., 2025 */
    int hour;       /* 0 to 23 */
    int minute;     /* 0 to 59 */
} DateTime;

/* ⭐ CHANGED: Sensor node structure with DateTime */
typedef struct SensorNode {
    int sensor_value;           /* Sensor data (integer) */
    DateTime timestamp;         /* Date and time format (DD/MM/YYYY HH:MM) */
    struct SensorNode* next;    /* For linked list implementation */
} SensorNode;

/* Priority Queue structure (Min-Heap based on time) */
typedef struct {
    SensorNode* head;           /* Head of linked list (earliest time) */
    size_t size;                /* Current number of elements */
    long long sum;              /* Running sum for average calculation */
} SensorQueue;

/* ===== STUDENT 1 FUNCTIONS: Add Data & Queue Size ===== */

/**
 * Create a new sensor queue
 * Returns: Pointer to new queue, or NULL on failure
 */
SensorQueue* sensor_queue_create(void);

/**
 * ⭐ CHANGED: Add sensor data with date and timestamp (Priority Queue Insert)
 * Maintains sorted order based on date-time (earliest date-time has highest priority)
 * 
 * @param q: Pointer to sensor queue
 * @param sensor_value: Integer sensor reading
 * @param day: Day (1-31)
 * @param month: Month (1-12)
 * @param year: Year (e.g., 2025)
 * @param hour: Hour (0-23)
 * @param minute: Minute (0-59)
 * @return: 0 on success, -1 on failure
 */
int sensor_enqueue(SensorQueue* q, int sensor_value, int day, int month, int year, int hour, int minute);

/**
 * Get current queue size
 * @param q: Pointer to sensor queue
 * @return: Number of elements in queue
 */
size_t sensor_queue_size(const SensorQueue* q);


/* ===== STUDENT 2 FUNCTIONS: Average & Peek ===== */

/**
 * Calculate average of all sensor values
 * Uses running sum for O(1) time complexity
 * 
 * @param q: Pointer to sensor queue
 * @return: Average value, or -1.0 if queue is empty
 */
double sensor_get_average(const SensorQueue* q);

/**
 * ⭐ CHANGED: Peek at the highest priority element (earliest date-time) without removing
 * @param q: Pointer to sensor queue
 * @param sensor_value: Output parameter for sensor value
 * @param day: Output parameter for day
 * @param month: Output parameter for month
 * @param year: Output parameter for year
 * @param hour: Output parameter for hour
 * @param minute: Output parameter for minute
 * @return: 0 on success, -1 if queue is empty
 */
int sensor_peek(const SensorQueue* q, int* sensor_value, int* day, int* month, int* year, int* hour, int* minute);


/* ===== STUDENT 3 FUNCTIONS: Delete & Display ===== */

/**
 * Delete the highest priority element (earliest time)
 * Priority Queue dequeue operation
 * 
 * @param q: Pointer to sensor queue
 * @return: 0 on success, -1 if queue is empty
 */
int sensor_dequeue(SensorQueue* q);

/**
 * ⭐ CHANGED: Delete all data before a given date-time (outdated data)
 * @param q: Pointer to sensor queue
 * @param day: Day threshold
 * @param month: Month threshold
 * @param year: Year threshold
 * @param hour: Hour threshold
 * @param minute: Minute threshold
 * @return: Number of elements deleted
 */
size_t sensor_delete_before(SensorQueue* q, int day, int month, int year, int hour, int minute);

/**
 * Display all elements in priority order (earliest to latest)
 * @param q: Pointer to sensor queue
 */
void sensor_display_all(const SensorQueue* q);

/**
 * Destroy the queue and free all memory
 * @param q: Pointer to sensor queue
 */
void sensor_queue_destroy(SensorQueue* q);


/* ===== UTILITY FUNCTIONS ===== */

/**
 * ⭐ CHANGED: Compare two date-times
 * @return: -1 if dt1 < dt2, 0 if dt1 == dt2, 1 if dt1 > dt2
 */
int datetime_compare(DateTime dt1, DateTime dt2);

/**
 * ⭐ CHANGED: Validate date and time format
 * @return: 1 if valid, 0 if invalid
 */
int datetime_is_valid(int day, int month, int year, int hour, int minute);

/**
 * ⭐ CHANGED: Convert date-time to string format (DD/MM/YYYY HH:MM)
 * @param dt: DateTime structure
 * @param buffer: Output buffer (must be at least 17 bytes)
 */
void datetime_to_string(DateTime dt, char* buffer);

#endif /* SENSOR_H */
