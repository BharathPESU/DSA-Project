/*
 * main.c
 * Interactive Sensor Data Logger using Priority Queue
 * 
 * ⭐ CHANGED: Commands now use date format (DD/MM/YYYY HH:MM)
 *   add <value> <day> <month> <year> <hour> <minute>  - Add sensor data with date-timestamp
 *   avg                                                 - Display current average
 *   size                                                - Display queue size
 *   peek                                                - View highest priority element
 *   dequeue                                             - Remove highest priority element
 *   delete <day> <month> <year> <hour> <minute>        - Delete all data before given date-time
 *   display                                             - Display all elements
 *   help                                                - Show command list
 *   quit                                                - Exit program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sensor.h"

/* ⭐ CHANGED: Help menu updated for date-time format */
void print_help(void) {
    printf("\n========================================================================\n");
    printf("   Sensor Data Logger - Commands (Date-Time Format)\n");
    printf("========================================================================\n");
    printf("add <value> <day> <month> <year> <hour> <minute>\n");
    printf("    - Add sensor reading with date and time\n");
    printf("    - Example: add 25 18 11 2025 14 30\n");
    printf("    - Format: DD MM YYYY HH MM\n");
    printf("    - Date: Day (1-31), Month (1-12), Year (1900-2100)\n");
    printf("    - Time: Hour (0-23), Minute (0-59)\n\n");
    printf("avg\n");
    printf("    - Show average of all sensor values\n\n");
    printf("size\n");
    printf("    - Show current queue size\n\n");
    printf("peek\n");
    printf("    - View highest priority (earliest date-time) without removing\n\n");
    printf("dequeue\n");
    printf("    - Remove highest priority element\n\n");
    printf("delete <day> <month> <year> <hour> <minute>\n");
    printf("    - Delete all data before given date-time\n");
    printf("    - Example: delete 15 11 2025 12 0\n\n");
    printf("display\n");
    printf("    - Display all sensor data in priority order\n\n");
    printf("help\n");
    printf("    - Show this help menu\n\n");
    printf("quit\n");
    printf("    - Exit the program\n");
    printf("========================================================================\n\n");
}

void print_banner(void) {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   SENSOR DATA LOGGER - DSA PROJECT    ║\n");
    printf("║    Priority Queue Implementation      ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("\nType 'help' for available commands\n");
}

int main(void) {
    SensorQueue* queue = sensor_queue_create();
    if (!queue) {
        fprintf(stderr, "Failed to create sensor queue\n");
        return 1;
    }

    print_banner();

    char line[256];
    int running = 1;

    while (running) {
        printf("> ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            break;
        }

        /* Remove newline */
        line[strcspn(line, "\n")] = 0;

        /* Skip empty lines */
        if (strlen(line) == 0) {
            continue;
        }

        char command[64];
        int value, day, month, year, hour, minute;  /* ⭐ CHANGED: Added day, month, year */

        /* Parse command */
        if (sscanf(line, "%63s", command) != 1) {
            continue;
        }

        /* ===== EXIT COMMAND ===== */
        if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            running = 0;
            printf("Exiting program...\n");
        }
        
        /* ===== HELP COMMAND ===== */
        else if (strcmp(command, "help") == 0) {
            print_help();
        }
        
        /* ⭐ CHANGED: ADD DATA - now requires date parameters */
        else if (strcmp(command, "add") == 0) {
            if (sscanf(line, "%*s %d %d %d %d %d %d", &value, &day, &month, &year, &hour, &minute) == 6) {
                if (sensor_enqueue(queue, value, day, month, year, hour, minute) == 0) {
                    printf("✓ Added: Value=%d, Date-Time=%02d/%02d/%04d %02d:%02d\n", 
                           value, day, month, year, hour, minute);
                } else {
                    printf("✗ Failed to add data\n");
                }
            } else {
                printf("Usage: add <sensor_value> <day> <month> <year> <hour> <minute>\n");
                printf("Example: add 25 18 11 2025 14 30 (adds value 25 at 18/11/2025 14:30)\n");
            }
        }
        
        /* ===== STUDENT 1: QUEUE SIZE ===== */
        else if (strcmp(command, "size") == 0) {
            printf("Current queue size: %zu\n", sensor_queue_size(queue));
        }
        
        /* ===== STUDENT 2: AVERAGE ===== */
        else if (strcmp(command, "avg") == 0 || strcmp(command, "average") == 0) {
            double avg = sensor_get_average(queue);
            if (avg < 0) {
                printf("Queue is empty. Average: N/A\n");
            } else {
                printf("Current average: %.2f\n", avg);
            }
        }
        
        /* ⭐ CHANGED: PEEK - now shows date along with time */
        else if (strcmp(command, "peek") == 0) {
            int peek_value, peek_day, peek_month, peek_year, peek_hour, peek_minute;
            if (sensor_peek(queue, &peek_value, &peek_day, &peek_month, &peek_year, &peek_hour, &peek_minute) == 0) {
                printf("Highest priority (earliest date-time):\n");
                printf("  Date-Time: %02d/%02d/%04d %02d:%02d\n", peek_day, peek_month, peek_year, peek_hour, peek_minute);
                printf("  Sensor Value: %d\n", peek_value);
            } else {
                printf("Queue is empty.\n");
            }
        }
        
        /* ⭐ CHANGED: DEQUEUE - now shows date along with time */
        else if (strcmp(command, "dequeue") == 0 || strcmp(command, "remove") == 0) {
            int peek_value, peek_day, peek_month, peek_year, peek_hour, peek_minute;
            if (sensor_peek(queue, &peek_value, &peek_day, &peek_month, &peek_year, &peek_hour, &peek_minute) == 0) {
                if (sensor_dequeue(queue) == 0) {
                    printf("✓ Removed: Value=%d, Date-Time=%02d/%02d/%04d %02d:%02d\n", 
                           peek_value, peek_day, peek_month, peek_year, peek_hour, peek_minute);
                }
            } else {
                printf("Queue is empty.\n");
            }
        }
        
        /* ⭐ CHANGED: DELETE BEFORE DATE-TIME - now requires date parameters */
        else if (strcmp(command, "delete") == 0) {
            if (sscanf(line, "%*s %d %d %d %d %d", &day, &month, &year, &hour, &minute) == 5) {
                size_t deleted = sensor_delete_before(queue, day, month, year, hour, minute);
                printf("✓ Deleted %zu entries before %02d/%02d/%04d %02d:%02d\n", 
                       deleted, day, month, year, hour, minute);
            } else {
                printf("Usage: delete <day> <month> <year> <hour> <minute>\n");
                printf("Example: delete 15 11 2025 12 0 (deletes all data before 15/11/2025 12:00)\n");
            }
        }
        
        /* ===== STUDENT 3: DISPLAY ALL ===== */
        else if (strcmp(command, "display") == 0 || strcmp(command, "list") == 0) {
            sensor_display_all(queue);
        }
        
        /* ===== UNKNOWN COMMAND ===== */
        else {
            printf("Unknown command: '%s'. Type 'help' for available commands.\n", command);
        }
    }

    /* Cleanup */
    printf("\nFinal queue size: %zu\n", sensor_queue_size(queue));
    if (sensor_queue_size(queue) > 0) {
        printf("Displaying remaining data:\n");
        sensor_display_all(queue);
    }
    
    sensor_queue_destroy(queue);
    printf("Memory cleaned up. Goodbye!\n");
    
    return 0;
}
