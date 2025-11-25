// #include<stdio.h>
// #include<stdlib.h>
// //implementation of singly linked list
// struct node{
//     int data;
//     struct node* next;
// };
// typedef struct node node;
// void insert_beg(node **head,int x){
// node *new=(node*)malloc(sizeof(node));
// if(new==NULL){
//     printf("memory not allocated\n");
// }else{
// new->data=x;
// new->next=(*head);
// (*head)=new;
// }
// }
// void insert_end(node **head,int x){
//     node *new=(node*)malloc(sizeof(node));
//     if(new==NULL){
//     printf("memory not allocated\n");
//     return ;
// }else{
//     new->data=x;
//     new->next=NULL;
//     node *temp=(*head);
//     while(temp->next!=NULL){
//         temp=temp->next;
//     }
//     temp->next=new;
// }
// }

// int delete_beg(node **head){
//     if((*head)==NULL){
//         return -1;
//     }else{
//         node *temp=(*head);
//         int x=temp->data;
//         (*head)=(*head)->next;
//         free(temp);
//         return x;
//     }
// }

// int delete_end(node **head){
//     node *temp=(*head),*prev;
//     int x;
//     if((*head)==NULL){
//         return -1;
//     }else if((*head)->next==NULL){
//         (*head)=NULL;
//         x=temp->data;
//         free(temp);
//         return x;
//     }else{
//         while(temp->next!=NULL){
//             prev=temp;
//             temp=temp->next;
//         }
//         prev->next=NULL;
//         x=temp->data;
//         free(temp);
//         return x;
//     }
// }

// void display(node *head){
//     while(head!=NULL){
//         printf("%d->",head->data);
//         head=head->next;
//     }
//     printf("NULL\n");
// }

// void insert_pos(node **head,int pos,int x){
//     node *curr=(*head),*prev,*new;
//     new=(node*)malloc(sizeof(node));
//     new->data=x;
//     new->next=NULL;
//     if(pos==1){
//         new->next=(*head);
//         (*head)=new;
//     }else{
//         int count=1;
//         while(curr!=NULL && count<pos){
//             prev=curr;
//             curr=curr->next;
//             count++;
//         }
//         if(count==pos){
//             prev->next=new;
//             new->next=curr;
//         }else if(++count==pos){
//             curr->next=new;
//         }else{
//             printf("invalid position");
//         }


//     }

// }

// int delete_pos(node **head,int pos){
//     if((*head)==NULL){
//         return -1;
//     }else{
//         int x;
//         node *temp=(*head),*prev;
//         if(pos==1){
//             (*head)=(*head)->next;
//             x=temp->data;
//             free(temp);
//             return x;
//         }else{
//             int count=1;
//             while(temp->next!=NULL && count<pos){
//                 prev=temp;
//                 temp=temp->next;
//                 count++;
//             }
//             //last node
//             if(count==pos){
//                 prev->next=temp->next;
//                 x=temp->data;
//                 free(temp);
//                 return x;
//             }else{
//                 printf("invalid position");
//                 return -1;
//             }

//         }
//     }
// }
// int main(){
//     struct node *head=NULL;
//     int choice,x,pos;
//     while(1){
//         printf("1)insert beg\n2)insert end\n3)delete beg\n4)delete end\n5)insert position\n6)delete position\nenter your choice:");
//         scanf("%d",&choice);
//         switch(choice){
//             case 1:
//             printf("enter number:");
//             scanf("%d",&x);
//             insert_beg(&head,x);
//             display(head);
//             break;
//             case 2:
//             printf("enter number:");
//             scanf("%d",&x);
//             insert_end(&head,x);
//             display(head);
//             break;
//             case 3:
//             x=delete_beg(&head);
//             printf("the deleted element is %d\n",x);
//             display(head);
//             break;
//             case 4:
//             x=delete_end(&head);
//             printf("the deleted element is %d\n",x);
//             display(head);
//             break;
//             case 5:
//             printf("enter number and position:");
//             scanf("%d%d",&x,&pos);
//             insert_pos(&head,pos,x);
//             display(head);
//             break;
//             case 6:
//             printf("enter the position to delete:");
//             scanf("%d",&pos);
//             x=delete_pos(&head,pos);
//             printf("the deleted element is %d\n",x);
//             display(head);
//             break;
//             default:
//             printf("invalid choice\n");
//             exit(1);
//             break;

            
//         }
//     }
//     return 0;
// }





//doubly linked list
#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node* prev;
    struct node* next;
};
typedef struct node node;

void insert_beg(node **head,int x){
    node* temp=(node*)malloc(sizeof(node));
    temp->data=x;
    temp->prev=NULL;
    temp->next=NULL;
    if(*(head)==NULL){
        *(head)=temp;
    }else{
        temp->next=(*head);
        (*head)->prev=temp;
        (*head)=temp;
    }
}

void insert_end(node **head,int x){
    node* new=(node*)malloc(sizeof(node)),*temp=(*head);
    new->data=x;
    new->prev=NULL;
    new->next=NULL;
    if((*head)==NULL){
        (*head)=temp;
    }else{
        while(temp->next!=NULL){
            temp=temp->next;
        }
        temp->next=new;
    }
}

int delete_beg(node **head){
    int x;
    node *temp=(*head);
if((*head)==NULL){
    return -1;
}else if((*head)->next==NULL && (*head)->prev==NULL){
    x=(*head)->data;
    free((*head));
    (*head)=NULL;
    return x;
}else{
    (*head)=(*head)->next;
    x=temp->data;
    free(temp);
    return x;
}

}

int delete_end(node **head){
    int x;
    node *temp=(*head);
    if((*head)==NULL){
        printf("the lest is empty");
        return -1;
    }else if(temp->next==NULL && temp->prev==NULL){
        x=temp->data;
        free(temp);
        (*head)=NULL;
        return x;
    }else{
        while(temp->next!=NULL){
            temp=temp->next;
        }
         x=temp->data;
        temp->prev->next=NULL;
       
        free(temp);
        return x;
        
    }
}

void insert_pos(node **head,int pos,int x){
    node *temp=(*head);
    node *new=(node*)malloc(sizeof(node));
    new->data=x;
    new->next=NULL;
    new->prev=NULL;
    if(pos==1){
        new->next=(*head);
        (*head)->prev=new;
        (*head)=new;
    }else{
        int count=1;
        while(temp!=NULL && count<pos-1 ){
            temp=temp->next;
            count++;
        }
        if(count==pos && temp!=NULL){
            temp->prev->next=new;
            new->prev=temp->prev;
            new->next=temp;
            temp->prev=new;
        }else if(pos==count+1 && temp->next==NULL){
            temp->next=new;
            new->prev=temp;
        }else{
            printf("invalid position");
        }
    }
}

int delete_pos(node **head,int pos){
    node *temp=(*head);
    int x;
    if(temp==NULL){
        printf("list is empty");
        return -1;
    }else{
        if(pos==1){
            x=temp->data;
            (*head)=(*head)->next;
            (*head)->prev=NULL;
            free(temp);
            return x;
        }else{
            int count=1;
            while(temp->next!=NULL && count<pos){
                temp=temp->next;
                count++;
            }
            if(count==pos && temp->next!=NULL){
                x=temp->data;
                temp->prev->next=temp->next;
                temp->next->prev=temp->prev;
                free(temp);
                return x;
            }else if(count==pos && temp->next==NULL){
                x=temp->data;
                temp->prev->next=NULL;
                free(temp);
                return x;
            }else{
                printf("invalid position");
                return -1;
            }
        }
    }
}
void display(node *head){
    while(head!=NULL){
        printf("<-%d->",head->data);
        head=head->next;
    }
    printf("NULL\n");
}


int main(){
    struct node *head=NULL;
    int choice,x,pos;
    while(1){
        printf("1)insert beg\n2)insert end\n3)delete beg\n4)delete end\n5)insert position\n6)delete position\nenter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            printf("enter number:");
            scanf("%d",&x);
            insert_beg(&head,x);
            display(head);
            break;
            case 2:
            printf("enter number:");
            scanf("%d",&x);
            insert_end(&head,x);
            display(head);
            break;
            case 3:
            x=delete_beg(&head);
            printf("the deleted element is %d\n",x);
            display(head);
            break;
            case 4:
            x=delete_end(&head);
            printf("the deleted element is %d\n",x);
            display(head);
            break;
            case 5:
            printf("enter number and position:");
            scanf("%d%d",&x,&pos);
            insert_pos(&head,pos,x);
            display(head);
            break;
            case 6:
            printf("enter the position to delete:");
            scanf("%d",&pos);
            x=delete_pos(&head,pos);
            printf("the deleted element is %d\n",x);
            display(head);
            break;
            default:
            printf("invalid choice\n");
            exit(1);
            break;

            
        }
    }
    return 0;
}