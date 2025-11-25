#include<stdio.h>
#include<stdlib.h>
int a[10][10];
int visit[10];
int n,v,f=-1,r=-1;
int q[100];
void creategraph();
void bfs(int v);
void qinsert(int v);
int qdel();
int empty();
int main(){
    int v;
    printf("enter the no of vertices\n");
    scanf("%d",&n);
    creategraph();
    printf("enter the src vertices\n");
    scanf("%d",&v);
    printf("the vertices reachable from the src vertex %d using dfs traversal are ",v);
    dfs(v);
    return 0;
}

void creategraph(){
    int i,j;
    while(1){
        printf("enter the src and dest of vertex");
        scanf("%d%d",&i,&j);
        if(i==0 && j==0){
            break;
        }else{
            a[i][j]=1;
        }
    }
}

void bfs(int v){
    int w;
    visit[v]=1;
    printf("%d",v);
    qinsert(v);
    while(!empty()){
        v=qdel();
        for(w=1;w<=n;w++){
            if(a[v][w]==1 && visit[w]==0){
                visit[w]=1;
                printf("%d",w);
                qinsert(w);
            }
        }
    }
}

void qinsert(int v){
    r++;
    q[r]=v;
    if(f==-1)
    f=0;

}

int qdel(){
    int x=q[f];
    if(f==r)
    f=r=-1;
    else
    f--;
    return x;
}

int empty(){
    if(q[f]==-1 && q[r]==-1){
        return 1;
    }
    return 0;
}

