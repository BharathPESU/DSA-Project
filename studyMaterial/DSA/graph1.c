#include<stdio.h>
#include<stdlib.h>
int a[10][10];
int visit[10];
int n;
void creategraph();
void dfs(int v);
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

void dfs(int v){
    int w;
    visit[v]=1;
    printf("%d",v);
    for(w=1;w<n;w++){
        if(a[v][w]==1 && visit[w]==0){
            dfs(w);
        }   
    }
    return;
}


// #include<stdio.h>
// #include<stdlib.h>

// int a[10][10];
// int visit[10];
// int n;

// void creategraph();
// void dfs(int v);

// int main() {
//     int v;
//     printf("enter the no of vertices\n");
//     scanf("%d", &n);
//     creategraph();
//     printf("enter the src vertex\n");
//     scanf("%d", &v);
//     printf("the vertices reachable from the src vertex %d using dfs traversal are: ", v);
//     dfs(v);
//     return 0;
// }

// void creategraph() {
//     int i, j;
//     // initialize adjacency matrix to 0
//     for(i = 0; i < n; i++) {
//         for(j = 0; j < n; j++) {
//             a[i][j] = 0;
//         }
//     }

//     printf("enter the src and dest of vertex (0 0 to stop)\n");
//     while(1) {
//         scanf("%d%d", &i, &j);
//         if(i == 0 && j == 0) {
//             break;
//         } else {
//             if(i >= 1 && i <= n && j >= 1 && j <= n) {
//                 a[i][j] = 1;   // for directed graph
//                 // a[j][i] = 1; // uncomment this line if graph is undirected
//             } else {
//                 printf("invalid edge! vertices must be between 1 and %d\n", n);
//             }
//         }
//     }
// }

// void dfs(int v) {
//     int w;
//     visit[v] = 1;
//     printf("%d ", v);
//     for(w = 1; w <= n; w++) {
//         if(a[v][w] == 1 && visit[w] == 0) {
//             dfs(w);
//         }
//     }
//     return;
// }
