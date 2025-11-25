#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node* link;
};
typedef struct Node Node;

// Queue structure
typedef struct {
    Node *front, *rear;
} Queue;

// Initialize queue
void initQueue(Queue *q) {
    q->front = q->rear = NULL;
}

// Insert element into circular queue
void enQueue(Queue *q, int value) {
    Node *temp = (Node*)malloc(sizeof(Node));
    if (!temp) {
        printf("Memory allocation failed!\n");
        return;
    }
    temp->data = value;

    if (q->front == NULL) {   // First element
        q->front = q->rear = temp;
        temp->link = q->front;
    } else {
        q->rear->link = temp;
        q->rear = temp;
        q->rear->link = q->front;  // Maintain circular link
    }
    printf("%d inserted\n", value);
}

// Delete element from circular queue
int deQueue(Queue *q) {
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return -9999;
    }

    int value;
    if (q->front == q->rear) {   // Only one element
        value = q->front->data;
        free(q->front);
        q->front = q->rear = NULL;
    } else {
        Node *temp = q->front;
        value = temp->data;
        q->front = q->front->link;
        q->rear->link = q->front;  // Maintain circular link
        free(temp);
    }
    return value;
}

// Display elements of circular queue
void displayQueue(Queue *q) {
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return;
    }

    Node *temp = q->front;
    printf("Elements in Circular Queue: ");
    do {
        printf("%d ", temp->data);
        temp = temp->link;
    } while (temp != q->front);
    printf("\n");
}

// Peek at front element
int peek(Queue *q) {
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return -9999;
    }
    return q->front->data;
}

// Main function (menu driven)
int main() {
    Queue q;
    initQueue(&q);

    int choice, element;
    while (1) {
        printf("\n--- Circular Queue using Linked List ---\n");
        printf("1. Insert\n2. Delete\n3. Display\n4. Peek\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter element: ");
            scanf("%d", &element);
            enQueue(&q, element);
            break;

        case 2:
            element = deQueue(&q);
            if (element != -9999)
                printf("Deleted element: %d\n", element);
            break;

        case 3:
            displayQueue(&q);
            break;

        case 4:
            element = peek(&q);
            if (element != -9999)
                printf("Front element: %d\n", element);
            break;

        case 5:
            exit(0);

        default:
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
