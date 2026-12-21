#include <stdio.h>
#define MAX 100
int a[MAX+1][MAX+1],seen[MAX+1],n;

void dfs(int u){
    int v;
    seen[u]=1;
    for(v=1;v<=n;v++)
        if(a[u][v] && !seen[v]){
            printf("%d -> %d\n",u,v);
            dfs(v);
        }
}
void bfs(int s){
    int q[MAX],f=0,r=0,u,v;
    seen[s]=1;
    q[r++]=s;
    while(f<r){
        u=q[f++];
        for(v=1;v<=n;v++)
            if(a[u][v] && !seen[v]){
                seen[v]=1;
                q[r++]=v;
                printf("%d\n",v);
            }
    }
}
void create(void){
    int i,j;
    printf("\nEnter the number of vertices of the digraph: ");
    fflush(stdout);
    if(scanf("%d",&n)!=1 || n<1 || n>MAX){
        n=0; puts("Invalid size"); return;
    }
    puts("Enter the adjacency matrix of the graph:");
    for(i=1;i<=n;i++)
        for(j=1;j<=n;j++)
            if(scanf("%1d",&a[i][j])!=1 || a[i][j]>1){
                n=0; puts("Invalid matrix"); return;
            }
}
int main(void){
    int c,i,s,all;
    for(;;){
        puts("1.Create Graph\n2.BFS\n3.Check graph connected or not(DFS)");
        printf("4.Exit\nEnter your choice: ");
        fflush(stdout);
        if(scanf("%d",&c)!=1 || c==4) break;
        if(c==1){ create(); continue; }
        if(c!=2 && c!=3){ puts("Invalid choice"); continue; }
        if(!n){ puts("Create Graph first"); continue; }
        if(c==2)
            printf("\nEnter the source vertex to find other nodes reachable or not: ");
        else printf("\nEnter the source vertex to find the connectivity: ");
        fflush(stdout);
        if(scanf("%d",&s)!=1) break;
        if(s<1 || s>n){ puts("Invalid vertex"); continue; }
        for(i=1;i<=n;i++) seen[i]=0;
        if(c==2){
            puts("The reachable vertices are:");
            bfs(s);
            for(i=1;i<=n;i++)
                if(!seen[i]) printf("The vertex that is not reachable %d\n",i);
        }else{
            dfs(s);
            all=1;
            for(i=1;i<=n;i++) if(!seen[i]) all=0;
            puts(all?"Graph is Connected":"Graph is not Connected");
        }
    }
    return 0;
}
