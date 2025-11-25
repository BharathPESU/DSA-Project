#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct node {
    char data[100];
    struct node *prev,*next;
};

typedef struct node node;

void insert_music(node **head,char music[],int *count){
    node *new=(node*)malloc(sizeof(node));
    strcpy(new->data,music);
    new->next=new;
    new->prev=new;
    //empty
    if((*head)==NULL){
        (*head)=new;
    }else if((*head)->next==(*head) && (*head)->prev==(*head)){//one node
        (*head)->next=new;
        new->prev=(*head);
        (*head)->prev=new;
        new->next=(*head);
    }else{
        (*head)->prev->next=new;
        new->prev=(*head)->prev;
        (*head)->prev=new;
        new->next=(*head);
    }
    (*count)++;
}

void display(node *head){
    node *temp=head;
    while(temp->next!=head){
        printf("%s->",temp->data);
        temp=temp->next;
    }
    printf("%s\n",temp->data);
}
int main(){
    node *head=NULL;
    int count=0,choice,k;
    node *temp;
    char music[100];
    while(1){
        printf("1)input music\n2)rotate music\nenter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            printf("\nenter music name:");
            scanf("%s",music);
            insert_music(&head,music,&count);
            display(head);
            break;
            case 2:
            printf("\nenter the value of k:");
            scanf("%d",&k);
            k=k%count;
            temp=head;
            for(int i=0;i<k;i++){
                temp=temp->next;
            }
            display(temp);
            break;
            default:
            printf("invalid choice");
            break;
        }
    }
    return 0;
}