#include<stdio.h>
#include<stdlib.h>

struct ele{
    int data;
    int pty;
};

void insert(struct ele *pq,struct ele key,int *count){
    int i,j;
    i=*count;
    ++*count;
    j=(i-1)/2;
    while(i>0 && key.pty>pq[j].pty){
        pq[i]=pq[j];
        i=j;
        j=(i-1)/2;
    }
    pq[i]=key;
}

void display(struct ele *pq,int count);
struct ele delete(struct ele *pq,int *count );
void heapify(struct ele *h,int n);
int main(){
    struct ele pq[100];
    struct ele temp;
    int count=0,ch;
    while(1){
        printf("\n1)Insert\n2)Delete\n");
        printf("enter your choice:");
        scanf("%d",&ch);
        switch(ch){
            case 1:printf("enter the data and pty\n");
            scanf("%d%d",&temp.data,&temp.pty);
            insert(pq,temp,&count);
            display(pq,count);
            break;
            case 2:temp=delete(pq,&count);
            display(pq,count);
            break;
            default:printf("invalid choice");
            break;
        }
    }
    return 0;
}


void display(struct ele *pq,int count){
    int i;
    printf("\nthe elements in the priority queue are ");
    for(i=0;i<count;i++){
        printf("data=%d,pty=%d\n",pq[i].data,pq[i].pty);
    }
    printf("\n");
}

struct ele delete(struct ele *pq,int *count ){
    struct ele temp;
    temp=pq[0];
    pq[0]=pq[*count-1];
    *count--;
    heapify(pq,*count-1);
    return temp;
}

void heapify(struct ele *h,int n){
    int i,j=0;
    struct ele key;
    key=h[j];
    
        while(i<=n){
            if((i+1)<=n){
                if(h[i+1].pty>h[i].pty)
                i++;
            }
            if(key.pty<h[i].pty){
                h[j]=h[i];
                j=i;
                i=2*j+1;
            }else{
                break;
            }

        
    }
    h[j]=key;
}