#include <stdio.h>
#include <stdlib.h>

struct node {
    char data;
    struct node *left, *right;
};
typedef struct node t_node;

void preorder(t_node *p) {
    if (p != NULL) {
        printf("%c ", p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

void inorder(t_node *p) {
    if (p != NULL) {
        inorder(p->left);
        printf("%c ", p->data);
        inorder(p->right);
    }
}

void postorder(t_node *p) {
    if (p != NULL) {
        postorder(p->left);
        postorder(p->right);
        printf("%c ", p->data);
    }
}

int isoper(char ch) {
    switch (ch) {
        case '+':
        case '-':
        case '*':
        case '/': return 1;
        default: return 0;
    }
}

void push(struct node *stk[], int *t, struct node *temp) {
    (*t)++;
    stk[*t] = temp;
}

struct node *pop(struct node *stk[], int *t) {
    struct node *x = stk[*t];
    (*t)--;
    return x;
}

struct node* construct(char *postfix) {
    struct node *stk[100];
    int top = -1;
    char ch;
    int i = 0;

    while (postfix[i] != '\0') {
        ch = postfix[i];
        struct node *temp = (struct node*)malloc(sizeof(struct node));
        temp->data = ch;
        temp->left = temp->right = NULL;

        if (isoper(ch)) {
            temp->right = pop(stk, &top);
            temp->left = pop(stk, &top);
        }
        push(stk, &top, temp);
        i++;
    }
    return pop(stk, &top);
}

int eval(struct node *t){
    int x;
    switch(t->data){
        case '+':return (eval(t->left)+eval(t->right));
        case '-':return (eval(t->left)-eval(t->right));
        case '*':return (eval(t->left)*eval(t->right));
        case '/':return (eval(t->left)/eval(t->right));
        default:printf("%c",t->data);
        scanf("%d",&x);
    }
}
int main() {
    struct node *root = NULL;
    char postfix[100];

    printf("Enter the postfix expression: ");
    scanf("%s", postfix);

    root = construct(postfix);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nInorder: ");
    inorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\n");

    int res=eval(root);
    printf("result:%d",res);
    return 0;
}
