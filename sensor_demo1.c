#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "sensor.h"

/*
 * Interactive sensor demo - takes input from user
 * Commands:
 *   add <value>           - Add a sensor reading with current timestamp
 *   add <value> <time>    - Add a sensor reading with specific timestamp
 *   avg                   - Display current average
 *   size                  - Display queue size
 *   purge_time <seconds>  - Purge readings older than N seconds
 *   purge_size <max>      - Purge to keep max N readings
 *   list                  - List all current readings
 *   help                  - Show this help
 *   quit                  - Exit program
 */

void print_help(void) {
    printf("\n=== Sensor Queue Commands ===\n");
    printf("  add <value>            - Add sensor reading (e.g., add 25.5)\n");
    printf("  add <value> <time>     - Add reading with timestamp (e.g., add 25.5 1698700000)\n");
    printf("  avg                    - Show current average\n");
    printf("  size                   - Show queue size\n");
    printf("  purge_time <seconds>   - Remove readings older than N seconds\n");
    printf("  purge_size <max>       - Keep only max N readings\n");
    printf("  list                   - List all readings with timestamps\n");
    printf("  help                   - Show this help\n");
    printf("  quit                   - Exit\n");
    printf("=============================\n\n");
}

void list_readings(const SensorQueue* q) {
    if (!q || q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }
    
    printf("\n--- Current Readings (oldest to newest) ---\n");
    SensorNode* cur = q->head;
    int index = 1;
    time_t now = time(NULL);
    
    while (cur) {
        time_t age = now - cur->timestamp;
        printf("[%d] value=%.2f  timestamp=%ld  age=%lds\n", 
               index++, cur->value, (long)cur->timestamp, (long)age);
        cur = cur->next;
    }
    printf("--------------------------------------------\n\n");
}

int main(void) {
    SensorQueue* q = sensor_queue_create();
    if (!q) {
        fprintf(stderr, "Failed to create sensor queue\n");
        return 1;
    }

    printf("Interactive Sensor Queue Demo\n");
    printf("Type 'help' for available commands\n\n");

    char line[256];
    int running = 1;

    while (running) {
        printf("> ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            break;
        }

        // Remove newline
        line[strcspn(line, "\n")] = 0;

        // Skip empty lines
        if (strlen(line) == 0) {
            continue;
        }

        char command[64];
        double value;
        long timestamp;
        int num_scanned;

        // Parse command
        if (sscanf(line, "%63s", command) != 1) {
            continue;
        }

        if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            running = 0;
            printf("Exiting...\n");
        }
        else if (strcmp(command, "help") == 0) {
            print_help();
        }
        else if (strcmp(command, "add") == 0) {
            num_scanned = sscanf(line, "%*s %lf %ld", &value, &timestamp);
            if (num_scanned >= 1) {
                time_t ts = (num_scanned == 2) ? (time_t)timestamp : 0;
                if (sensor_enqueue(q, value, ts) == 0) {
                    printf("Added: %.2f (timestamp: %ld)\n", value, (long)(ts ? ts : time(NULL)));
                } else {
                    printf("Error: Failed to add reading\n");
                }
            } else {
                printf("Usage: add <value> [timestamp]\n");
            }
        }
        else if (strcmp(command, "avg") == 0) {
            double avg = sensor_get_average(q);
            if (isnan(avg)) {
                printf("Queue is empty, average: N/A\n");
            } else {
                printf("Current average: %.3f\n", avg);
            }
        }
        else if (strcmp(command, "size") == 0) {
            printf("Queue size: %zu\n", sensor_queue_size(q));
        }
        else if (strcmp(command, "purge_time") == 0) {
            long window;
            if (sscanf(line, "%*s %ld", &window) == 1) {
                size_t removed = sensor_purge_older_than(q, (time_t)window);
                printf("Removed %zu readings older than %ld seconds\n", removed, window);
            } else {
                printf("Usage: purge_time <seconds>\n");
            }
        }
        else if (strcmp(command, "purge_size") == 0) {
            size_t max_size;
            if (sscanf(line, "%*s %zu", &max_size) == 1) {
                size_t removed = sensor_purge_to_size(q, max_size);
                printf("Removed %zu readings to maintain size <= %zu\n", removed, max_size);
            } else {
                printf("Usage: purge_size <max_size>\n");
            }
        }
        else if (strcmp(command, "list") == 0) {
            list_readings(q);
        }
        else {
            printf("Unknown command: '%s'. Type 'help' for available commands.\n", command);
        }
    }

    printf("Final queue size: %zu\n", sensor_queue_size(q));
    sensor_queue_destroy(q);
    return 0;
}
