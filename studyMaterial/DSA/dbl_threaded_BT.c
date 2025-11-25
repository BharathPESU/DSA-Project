#include<stdio.h>
#include<stdlib.h>

struct node{
    int data;
    struct node *left,*right;
    bool lthread,rthread;
};


struct node *temp,*curr;
temp=(struct node*)malloc(sizeof(struct node));
temp->data=x;
temp->left=temp                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 


int main(){
    int ch,x;
    struct node *root;
    root=NULL;
    while(1){
        printf("1)create TBT\n2)inorder\n");
        printf("enter your choice:");
        scanf("%d",&ch);
        switch(ch){
            case 1:printf("enter the value of x:");
            scanf("%d",&x);
            root=construct(root,x);
            break;
            case 2:
            inorder(root);break;
        }

    }
    return 0;
}