#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct node{
    int key;
    char name[100];
    struct node* next;
};
struct hash{
    struct node *head;
    int count;
};

void delete(struct hash *ht,int sz,int key);
void insert(struct hash *ht,int tablesz,int key,char *name);
void display(struct hash *ht,int sz);

int main(){
    struct hash *ht;
    int tablesz;
    int choice;
    char name[100];
    int key;
    printf("enter the size of the hashtable \n");
    scanf("%d",&tablesz);
    ht=(struct hash*)malloc(sizeof(struct hash));
    for(int i=0;i<tablesz;i++){
        ht[i].head=NULL;
        ht[i].count=0;
    }
    while(1){
        display(ht,tablesz);
        printf("\n1)insert\n2)delete\n3)search\nenter your choice: ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
        printf("enter the key and name\n");
        scanf("%d%s",&key,name);
        insert(ht,tablesz,key,name);
        break;
        case 2:printf("enter the key to delete:");
        scanf("%d",&key);
        delete(ht,tablesz,key);
        break;

        }
    }
    return 0;
}

void insert(struct hash *ht,int tablesz,int key,char *name){
struct node *temp;
temp=(struct node*)malloc(sizeof(struct node));
temp->key=key;
strcpy(temp->name,name);
temp->next=NULL;

int index=key%tablesz;
temp->next=ht[index].head;
ht[index].head=temp;
ht[index].count++;

}

void display(struct hash *ht,int sz){
    int i;
    struct node *temp;
    printf("\n");
    for(i=0;i<sz;i++){
        printf("%d :",i);
        if(ht[i].head!=NULL){
            temp=ht[i].head;
            while(temp!=NULL){
                printf("%d- ",temp->key);
                printf("%s->",temp->name);
                temp=temp->next;
            }
        }
    }
}

void delete(struct hash *ht,int sz,int key){
    struct node *temp,*prev;
    int index=key%sz;
    prev=NULL;
    temp=ht[index].head;
    while(temp!=NULL && temp->key!=key){
        prev=temp;
        temp=temp->next;

    }
    if(temp==NULL){
        printf("key not found");
    }else if(prev==NULL){
    ht[index].head=temp->next;
    ht[index].count--;
    }else{
        prev->next=temp->next;
        free(temp);
         ht[index].count--;
    }
}
