/*
 * sensor.c
 * Implementation of Sensor Data Logger using Priority Queue
 */

#include "sensor.h"
#include <stdio.h>
#include <stdlib.h>

/* ===== UTILITY FUNCTIONS ===== */

/* ⭐ CHANGED: Compare date-time instead of just time */
int datetime_compare(DateTime dt1, DateTime dt2) {
    /* Compare year first */
    if (dt1.year < dt2.year) return -1;
    if (dt1.year > dt2.year) return 1;
    
    /* Then month */
    if (dt1.month < dt2.month) return -1;
    if (dt1.month > dt2.month) return 1;
    
    /* Then day */
    if (dt1.day < dt2.day) return -1;
    if (dt1.day > dt2.day) return 1;
    
    /* Then hour */
    if (dt1.hour < dt2.hour) return -1;
    if (dt1.hour > dt2.hour) return 1;
    
    /* Finally minute */
    if (dt1.minute < dt2.minute) return -1;
    if (dt1.minute > dt2.minute) return 1;
    
    return 0;  /* Equal */
}

/*  CHANGED: Validate date and time */
int datetime_is_valid(int day, int month, int year, int hour, int minute) {
    /* Basic validation */
    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;
    if (hour < 0 || hour > 23) return 0;
    if (minute < 0 || minute > 59) return 0;
    
    /* Days in each month (non-leap year) */
    int days_in_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    /* Check for leap year */
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
        days_in_month[2] = 29;
    }
    
    /* Validate day for the specific month */
    if (day > days_in_month[month]) return 0;
    
    return 1;
}

/* ⭐ CHANGED: Convert to DD/MM/YYYY HH:MM format */
void datetime_to_string(DateTime dt, char* buffer) {
    sprintf(buffer, "%02d/%02d/%04d %02d:%02d", dt.day, dt.month, dt.year, dt.hour, dt.minute);
}


/* ===== STUDENT 1 FUNCTIONS: Add Data & Queue Size ===== */

SensorQueue* sensor_queue_create(void) {
    SensorQueue* q = (SensorQueue*)malloc(sizeof(SensorQueue));
    if (!q) {
        fprintf(stderr, "Error: Memory allocation failed for queue\n");
        return NULL;
    }
    
    q->head = NULL;
    q->size = 0;
    q->sum = 0;
    
    return q;
}

/* ⭐ CHANGED: Function now takes date parameters (day, month, year) along with time */
int sensor_enqueue(SensorQueue* q, int sensor_value, int day, int month, int year, int hour, int minute) {
    /* Validate input */
    if (!q) {
        fprintf(stderr, "Error: Queue is NULL\n");
        return -1;
    }
    
    /* ⭐ CHANGED: Validate date and time together */
    if (!datetime_is_valid(day, month, year, hour, minute)) {
        fprintf(stderr, "Error: Invalid date-time format\n");
        fprintf(stderr, "  Day: 1-31, Month: 1-12, Year: 1900-2100\n");
        fprintf(stderr, "  Hour: 0-23, Minute: 0-59\n");
        return -1;
    }
    
    /* Create new node */
    SensorNode* new_node = (SensorNode*)malloc(sizeof(SensorNode));
    if (!new_node) {
        fprintf(stderr, "Error: Memory allocation failed for node\n");
        return -1;
    }
    
    /* ⭐ CHANGED: Set all date-time fields */
    new_node->sensor_value = sensor_value;
    new_node->timestamp.day = day;
    new_node->timestamp.month = month;
    new_node->timestamp.year = year;
    new_node->timestamp.hour = hour;
    new_node->timestamp.minute = minute;
    new_node->next = NULL;
    
    /* ⭐ CHANGED: Insert in priority order (sorted by date-time - earliest first) */
    if (q->head == NULL || datetime_compare(new_node->timestamp, q->head->timestamp) < 0) {
        /* Insert at head (new earliest date-time) */
        new_node->next = q->head;
        q->head = new_node;
    } else {
        /* Find correct position to maintain sorted order */
        SensorNode* current = q->head;
        while (current->next != NULL && 
               datetime_compare(new_node->timestamp, current->next->timestamp) >= 0) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
    
    /* Update queue metadata */
    q->size++;
    q->sum += sensor_value;
    
    return 0;
}

size_t sensor_queue_size(const SensorQueue* q) {
    if (!q) return 0;
    return q->size;
}


/* ===== STUDENT 2 FUNCTIONS: Average & Peek ===== */

double sensor_get_average(const SensorQueue* q) {
    if (!q || q->size == 0) {
        return -1.0;  /* Return -1.0 for empty queue */
    }
    
    return (double)q->sum / (double)q->size;
}

/* ⭐ CHANGED: Function now returns date along with time */
int sensor_peek(const SensorQueue* q, int* sensor_value, int* day, int* month, int* year, int* hour, int* minute) {
    if (!q || q->head == NULL) {
        return -1;  /* Queue is empty */
    }
    
    /* ⭐ CHANGED: Return highest priority element (earliest date-time) without removing */
    if (sensor_value) *sensor_value = q->head->sensor_value;
    if (day) *day = q->head->timestamp.day;
    if (month) *month = q->head->timestamp.month;
    if (year) *year = q->head->timestamp.year;
    if (hour) *hour = q->head->timestamp.hour;
    if (minute) *minute = q->head->timestamp.minute;
    
    return 0;
}


/* ===== STUDENT 3 FUNCTIONS: Delete & Display ===== */

int sensor_dequeue(SensorQueue* q) {
    if (!q || q->head == NULL) {
        fprintf(stderr, "Error: Queue is empty, cannot dequeue\n");
        return -1;
    }
    
    /* Remove highest priority element (head - earliest time) */
    SensorNode* temp = q->head;
    q->head = q->head->next;
    
    /* Update queue metadata */
    q->size--;
    q->sum -= temp->sensor_value;
    
    /* Free memory */
    free(temp);
    
    return 0;
}

/* ⭐ CHANGED: Function now takes date parameters along with time */
size_t sensor_delete_before(SensorQueue* q, int day, int month, int year, int hour, int minute) {
    if (!q) return 0;
    
    /* ⭐ CHANGED: Validate date-time */
    if (!datetime_is_valid(day, month, year, hour, minute)) {
        fprintf(stderr, "Error: Invalid date-time format\n");
        return 0;
    }
    
    /* ⭐ CHANGED: Create threshold with date and time */
    DateTime threshold;
    threshold.day = day;
    threshold.month = month;
    threshold.year = year;
    threshold.hour = hour;
    threshold.minute = minute;
    
    size_t deleted_count = 0;
    
    /* ⭐ CHANGED: Remove all nodes with date-time < threshold */
    while (q->head != NULL && datetime_compare(q->head->timestamp, threshold) < 0) {
        SensorNode* temp = q->head;
        q->head = q->head->next;
        
        q->size--;
        q->sum -= temp->sensor_value;
        deleted_count++;
        
        free(temp);
    }
    
    return deleted_count;
}

/* ⭐ CHANGED: Display function now shows date along with time */
void sensor_display_all(const SensorQueue* q) {
    if (!q) {
        printf("Error: Queue is NULL\n");
        return;
    }
    
    if (q->head == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    
    printf("\n========================================================================\n");
    printf("  Sensor Data (Priority Order - Earliest First)\n");
    printf("========================================================================\n");
    printf("%-6s %-20s %-15s\n", "Index", "Date-Time", "Sensor Value");
    printf("------------------------------------------------------------------------\n");
    
    SensorNode* current = q->head;
    int index = 1;
    char datetime_str[17];  /* ⭐ CHANGED: Larger buffer for date-time string */
    
    while (current != NULL) {
        datetime_to_string(current->timestamp, datetime_str);  /* ⭐ CHANGED: Use datetime_to_string */
        printf("%-6d %-20s %-15d\n", index, datetime_str, current->sensor_value);
        current = current->next;
        index++;
    }
    
    printf("========================================================================\n");
    printf("Total entries: %zu\n", q->size);
    printf("========================================================================\n\n");
}

void sensor_queue_destroy(SensorQueue* q) {
    if (!q) return;
    
    /* Free all nodes */
    SensorNode* current = q->head;
    while (current != NULL) {
        SensorNode* next = current->next;
        free(current);
        current = next;
    }
    
    /* Free queue structure */
    free(q);
}
