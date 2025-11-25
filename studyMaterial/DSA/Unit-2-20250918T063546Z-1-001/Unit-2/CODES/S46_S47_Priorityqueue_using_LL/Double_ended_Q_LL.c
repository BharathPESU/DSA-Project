#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Deque structure
typedef struct {
    Node *front;
    Node *rear;
} Deque;

// Initialize deque
void initDeque(Deque *dq) {
    dq->front = dq->rear = NULL;
}

// Create new node
Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// Insert at front
void insertFront(Deque *dq, int value) {
    Node *newNode = createNode(value);
    if (dq->front == NULL) {  // empty deque
        dq->front = dq->rear = newNode;
    } else {
        newNode->next = dq->front;
        dq->front = newNode;
    }
}

// Insert at rear
void insertRear(Deque *dq, int value) {
    Node *newNode = createNode(value);
    if (dq->rear == NULL) {  // empty deque
        dq->front = dq->rear = newNode;
    } else {
        dq->rear->next = newNode;
        dq->rear = newNode;
    }
}

// Delete from front
void deleteFront(Deque *dq) {
    if (dq->front == NULL) {
        printf("Deque is empty\n");
        return;
    }
    Node *temp = dq->front;
    dq->front = dq->front->next;
    if (dq->front == NULL)  // if list became empty
        dq->rear = NULL;
    free(temp);
}

// Delete from rear
void deleteRear(Deque *dq) {
    if (dq->rear == NULL) {
        printf("Deque is empty\n");
        return;
    }
    if (dq->front == dq->rear) {  // only one element
        free(dq->rear);
        dq->front = dq->rear = NULL;
    } else {
        Node *temp = dq->front;
        while (temp->next != dq->rear) { // reach second-last node
            temp = temp->next;
        }
        free(dq->rear);
        dq->rear = temp;
        dq->rear->next = NULL;
    }
}

// Display deque
void displayDeque(Deque *dq) {
    if (dq->front == NULL) {
        printf("Deque is empty\n");
        return;
    }
    Node *temp = dq->front;
    printf("Deque: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Main function
int main() {
    Deque dq;
    initDeque(&dq);
    printf("insert rear\n");
    insertRear(&dq, 10);
	displayDeque(&dq);
	printf("insert rear\n");
    insertRear(&dq, 20);
	displayDeque(&dq);
	printf("insert front\n");
    insertFront(&dq, 5);
	displayDeque(&dq);
	printf("insert front\n");
    insertFront(&dq, 2);
    displayDeque(&dq);
    printf("deleting front\n");
    deleteFront(&dq);
    displayDeque(&dq);
    printf("deleting rear\n");
    deleteRear(&dq);
    displayDeque(&dq);

    return 0;
}
