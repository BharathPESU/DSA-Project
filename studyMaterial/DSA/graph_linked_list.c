#include<stdio.h>
#include<stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *a[10];  // ✅ should be an array of pointers to struct node, not int*
int visit[10];
int n;

void creategraph();
void dfs(int v);
void insert(int i, int j);

void insert(int i, int j) {
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    temp->data = j;
    temp->next = a[i];
    a[i] = temp;
}

int main() {
    int v;
    printf("enter the no of vertices\n");
    scanf("%d", &n);
    creategraph();
    printf("enter the src vertex\n");
    scanf("%d", &v);
    printf("the vertices reachable from the src vertex %d using dfs traversal are: ", v);
    dfs(v);
    return 0;
}

void creategraph() {
    int i, j;
    // initialize adjacency list heads to NULL
    for (i = 1; i <= n; i++) {
        a[i] = NULL;
    }

    printf("enter the src and dest of vertex (0 0 to stop)\n");
    while (1) {
        scanf("%d%d", &i, &j);
        if (i == 0 && j == 0) {
            break;
        } else {
            if (i >= 1 && i <= n && j >= 1 && j <= n) {
                insert(i, j);       // directed edge
                // insert(j, i);    // uncomment for undirected graph
            } else {
                printf("invalid edge! vertices must be between 1 and %d\n", n);
            }
        }
    }
}

void dfs(int v) {
    struct node *p;
    visit[v] = 1;
    printf("%d ", v);
    for (p = a[v]; p != NULL; p = p->next) {
        if (visit[p->data] == 0) {
            dfs(p->data);
        }
    }
    return;
}
