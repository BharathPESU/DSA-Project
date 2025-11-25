#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int length=0;
char word[50];

struct trienode{
    struct trienode *child[256];
    int eow;
};
struct trienode* getnode();
void insert(struct trienode *root,char *key);
void display(struct trienode *curr);


struct trienode* getnode(){
    struct trienode *temp;
    temp=(struct trienode*)malloc(sizeof(struct trienode));
    for(int i=0;i<255;i++){
        temp->child[i]=NULL;
    }
    temp->eow=0;
    return temp;
}

void insert(struct trienode *root,char *key){
    struct trienode *curr;
    curr=root;
    int index;
    for(int i=0;key[i]!='\0';i++){
        index=key[i];
        if(curr->child[index]==NULL)
        curr->child[index]=getnode();
        curr=curr->child[index];
    }
    curr->eow=1;

}

void display(struct trienode *curr){
    int i,j;
    for(i=0;i<255;i++){
        if(curr->child[i]!=NULL){
            word[length++]=i;
            if(curr->child[i]->eow==1){
                printf("\n");
                for(j=0;j<length;j++){
                    printf("%c",word[j]);
                }
            }
              display(curr->child[i]);
        }
     
    }
     length--;

}

int search(struct trienode *root,char *key){
    struct trienode *curr;
    curr=root;
    int index;
    for(int i=0;key[i]!='\0';i++){
        index=key[i];
        if(curr->child[index]==NULL)
        return 0;
        curr=curr->child[index];
    }
    if(curr->eow==1)
    return 1;
    return 0;
    

}

int main(){
    struct trienode *root;
    root=getnode();
    int ch;
    char key[100];
    while(1){
        printf("\n1)insert\n2)display\n3)search\n4)delete\nenter your choice:");
        scanf("%d",&ch);
        switch(ch){
            case 1:
            printf("enter the keyword\n");
            scanf("%s",key);
            insert(root,key);
            break;
            case 2:
            length=0;
            display(root);
            break;
            case 3:
            char name[100];
            printf("enter the name to search:");
            scanf("%s",name);
            int x=search(root,name);
            if(x==1)
            printf("search element is found");
            else
            printf("the element not found");
            break;
            default:
            printf("invalid choice");
            break;

        }
    }
}