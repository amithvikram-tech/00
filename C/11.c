#include <stdio.h>
#define MAX 100
int a[MAX+1][MAX+1],seen[MAX+1],n;

void dfs(int u){
    int v;
    seen[u]=1;
    printf(" %d",u);
    for(v=1;v<=n;v++)
        if(a[u][v] && !seen[v]) dfs(v);
}
void bfs(int s){
    int q[MAX],f=0,r=0,u,v;
    seen[s]=1;
    q[r++]=s;
    while(f<r){
        u=q[f++];
        printf(" %d",u);
        for(v=1;v<=n;v++)
            if(a[u][v] && !seen[v]){
                seen[v]=1;
                q[r++]=v;
            }
    }
}
int main(void){
    int i,j,s;
    puts("City count (1-100)");
    if(scanf("%d",&n)!=1 || n<1 || n>MAX) return 1;
    puts("Matrix rows (1 for edge i to j, else 0)");
    for(i=1;i<=n;i++)
        for(j=1;j<=n;j++)
            if(scanf("%d",&a[i][j])!=1 ||
               (a[i][j]!=0 && a[i][j]!=1)) return 1;
    puts("Start city (1 to n)");
    if(scanf("%d",&s)!=1 || s<1 || s>n) return 1;
    printf("DFS"); dfs(s); puts("");
    for(i=1;i<=n;i++) seen[i]=0;
    printf("BFS"); bfs(s); puts("");
    return 0;
}
