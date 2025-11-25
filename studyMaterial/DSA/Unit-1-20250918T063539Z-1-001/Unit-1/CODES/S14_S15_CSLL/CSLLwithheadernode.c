#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

// Function prototypes
struct node* create_head();
void insert_front(struct node *head, int value);
void insert_end(struct node *head, int value);
void insert_at_position(struct node *head, int position, int value);
void delete_front(struct node *head);
void delete_end(struct node *head);
void delete_at_position(struct node *head, int position);
void delete_by_key(struct node *head, int key);
void destroy_list(struct node *head);
void display(struct node *head);

// Main function
int main() {
    struct node *head = create_head();
    int choice, value, position;

    while (1) {
        printf("\n--- Circular List Menu ---\n");
        printf("1. Display List\n");
        printf("2. Insert at Front\n");
        printf("3. Insert at End\n");
        printf("4. Insert at Given Position\n");
        printf("5. Delete from Front\n");
        printf("6. Delete from End\n");
        printf("7. Delete at Position\n");
        printf("8. Delete by Key Value\n");
        printf("9. Destroy List\n");
        printf("10. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display(head);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insert_front(head, value);
                break;
            case 3:
                printf("Enter value: ");
                scanf("%d", &value);
                insert_end(head, value);
                break;
            case 4:
                printf("Enter position: ");
                scanf("%d", &position);
                printf("Enter value: ");
                scanf("%d", &value);
                insert_at_position(head, position, value);
                break;
            case 5:
                delete_front(head);
                break;
            case 6:
                delete_end(head);
                break;
            case 7:
                printf("Enter position to delete: ");
                scanf("%d", &position);
                delete_at_position(head, position);
                break;
            case 8:
                printf("Enter key to delete: ");
                scanf("%d", &value);
                delete_by_key(head, value);
                break;
            case 9:
                destroy_list(head);
                break;
            case 10:
                destroy_list(head);
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}

// Create header node
struct node* create_head() {
    struct node *head_node = (struct node*)malloc(sizeof(struct node));
    head_node->data = 0; // stores count
    head_node->next = head_node;
    return head_node;
}

// Display list
void display(struct node *head) {
    struct node *current = head->next;
    if (current == head) {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (current != head) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("HEAD\n");
}

// Insert at front
void insert_front(struct node *head, int value) {
    struct node *new_node = (struct node*)malloc(sizeof(struct node));
    new_node->data = value;
    new_node->next = head->next;
    head->next = new_node;
    head->data++;
}

// Insert at end
void insert_end(struct node *head, int value) {
    struct node *new_node = (struct node*)malloc(sizeof(struct node));
    new_node->data = value;

    struct node *current = head->next;

    while (current->next != head)
        current = current->next;

    new_node->next = head;
    current->next = new_node;
    head->data++;
}

// Insert at a given position (1-based)
void insert_at_position(struct node *head, int position, int value) {
    if (position < 1 || position > head->data + 1) {
        printf("Invalid position.\n");
        return;
    }

    struct node *new_node = (struct node*)malloc(sizeof(struct node));
    new_node->data = value;

    struct node *current = head;
    for (int i = 1; i < position; i++)
        current = current->next;

    new_node->next = current->next;
    current->next = new_node;
    head->data++;
}

// Delete from front
void delete_front(struct node *head) {
    if (head->next == head) {
        printf("List is empty.\n");
        return;
    }

    struct node *to_delete = head->next;
    head->next = to_delete->next;
    free(to_delete);
    head->data--;
}

// Delete from end
void delete_end(struct node *head) {
    if (head->next == head) {
        printf("List is empty.\n");
        return;
    }

    struct node *current = head->next;
    struct node *prev = head;

    while (current->next != head) {
        prev = current;
        current = current->next;
    }

    prev->next = head;
    free(current);
    head->data--;
}

// Delete at a given position
void delete_at_position(struct node *head, int position) {
    if (position < 1 || position > head->data) {
        printf("Invalid position.\n");
        return;
    }

    struct node *current = head;
    for (int i = 1; i < position; i++)
        current = current->next;

    struct node *to_delete = current->next;
    current->next = to_delete->next;
    free(to_delete);
    head->data--;
}

// Delete node by key value
void delete_by_key(struct node *head, int key) {
    struct node *current = head->next;
    struct node *prev = head;

    while (current != head) {
        if (current->data == key) {
            prev->next = current->next;
            free(current);
            head->data--;
            printf("Node with value %d deleted.\n", key);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("Key not found.\n");
}

// Destroy the list (free all nodes)
void destroy_list(struct node *head) {
    struct node *current = head->next;
    struct node *to_delete;

    while (current != head) {
        to_delete = current;
        current = current->next;
        free(to_delete);
    }

    head->next = head;
    head->data = 0;
    printf("List destroyed.\n");
}
