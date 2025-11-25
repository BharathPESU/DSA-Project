#include<stdio.h>
#include<stdlib.h>
struct node {
    int data;
    struct node* right,*left;
};
typedef struct node t_node;

struct node *del(struct node **t,int x){
    struct node *prev,*curr;
    curr=*t;
    prev=NULL;
    while(curr!=NULL && x!=curr->data){
        prev=curr;
        if(x<curr->data){
            curr=curr->left;
        }else{
            curr=curr->right;
        }
    }

    if(curr==NULL)
    return t;

    if(curr->left==NULL || curr->right==NULL){

    }
}


void construct(t_node **p,int x){
    t_node *prev,*curr=(*p);
    t_node *temp=(t_node*)malloc(sizeof(t_node));
    temp->left=temp->right=NULL;
    temp->data=x;
    if((*p)==NULL){
        (*p)=temp;
    }else{
        prev=NULL;
        while(curr!=NULL){
            prev=curr;
            if(x<curr->data){
                curr=curr->left;
            }else{
                curr=curr->right;
            }
        }
        if(x<prev->data){
            prev->left=temp;
        }else{
            prev->right=temp;
        }
    }
}

void preorder(t_node *p){
    if(p!=NULL){
        printf("%d-",p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

void postorder(t_node *p){
    if(p!=NULL){
       preorder(p->left);
        preorder(p->right);
         printf("%d-",p->data);
    }
}

void inorder(t_node *p){
    if(p!=NULL){
        preorder(p->left);
        printf("%d-",p->data);
        preorder(p->right);
    }
}
int main(){
int ch,x;
t_node *root;
root=NULL;
while(1){
    printf("1)construct bst\n2)preorder\n3)inorder\n4)postorder\nenter your choice:");
    scanf("%d",&ch);
    switch(ch){
        case 1:
        printf("enter the value:");
        scanf("%d",&x);
        construct(&root,x);
        break;
        case 2:
        preorder(&root);
        break;
        case 3:
        inorder(&root);
        break;
        case 4:
        postorder(&root);
        break;

    }
}
}