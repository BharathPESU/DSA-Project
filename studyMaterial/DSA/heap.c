#include<stdio.h>
#include<stdlib.h>


void top_heap(int *h,int n);
void bot_heap(int *h,int n);

int main(){
    int h[100];
    int n;
    printf("enter the value of n:\n");
    scanf("%d",&n);
    printf("enter the elements:");
    for(int i=0;i<n;i++){
        scanf("%d",&h[i]);
    }
    // top_heap(h,n-1);
    bot_heap(h,n-1);
    printf("elements are\n");
    for(int i=0;i<n;i++){
        printf("%d ",h[i]);
    }
    return 0;
}


void top_heap(int *h,int n){
    int i,j,k,key;
    for(int k=1;k<=n;k++){
        i=k;
        key=h[j];
        j=(i-1)/2;
        while(i>0 && key<h[j]){
            h[i]=h[j];
            i=j;
            j=(i-1)/2;
        }
        h[i]=key;
    }
}

void bot_heap(int *h,int n){
    int i,j,k,key;
    for(int k=(n-1)/2;k>=0;k--){
        j=k;
        key=h[j];
        i=2*j+1;
        while(i<=n){
            if((i+1)<=n){
                if(h[i+1]>h[i])
                i++;
            }
            if(key<h[i]){
                h[j]=h[i];
                j=i;
                i=2*j+1;
            }

        }
    }
}