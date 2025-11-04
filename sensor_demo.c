#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

#include "sensor.h"

/*
 * Demonstration program that simulates periodic sensor readings being
 * enqueued, shows running average, and demonstrates automatic purging
 * by time window and fixed queue size.
 */

int main(void) {
    SensorQueue* q = sensor_queue_create();
    if (!q) {
        fprintf(stderr, "Failed to create sensor queue\n");
        return 1;
    }

    const int total_readings = 12;
    const int period_seconds = 1; /* simulate reading every second */
    const time_t window_seconds = 5; /* keep only last 5 seconds */
    const size_t max_size = 10; /* max queue size */

    srand((unsigned)time(NULL));

    printf("Starting sensor demo: will add %d readings, 1 per second.\n", total_readings);

    for (int i = 1; i <= total_readings; ++i) {
        /* simulate a sensor value between 20.0 and 30.0 */
        double value = 20.0 + (double)(rand() % 1000) / 100.0; /* 20.00 - 29.99 */
        if (sensor_enqueue(q, value, 0) != 0) {
            fprintf(stderr, "enqueue failed at iteration %d\n", i);
            break;
        }

        /* Purge by time window first */
        size_t removed_time = sensor_purge_older_than(q, window_seconds);
        /* Then ensure we don't exceed max size */
        size_t removed_size = sensor_purge_to_size(q, max_size);

        double avg = sensor_get_average(q);
        printf("[%02d] added=%.2f  size=%zu  removed_time=%zu removed_size=%zu  ",
               i, value, sensor_queue_size(q), removed_time, removed_size);
        if (isnan(avg)) {
            printf("avg=N/A\n");
        } else {
            printf("avg=%.3f\n", avg);
        }

        sleep(period_seconds);
    }

    printf("Final queue size: %zu, average: %f\n", sensor_queue_size(q), sensor_get_average(q));

    sensor_queue_destroy(q);
    return 0;
}
