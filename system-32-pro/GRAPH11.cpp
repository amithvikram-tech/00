/* Program 11 - BFS and DFS of a directed graph */
#include <stdio.h>
#ifdef __TURBOC__
#include <conio.h>
#endif
#define MAX 10
int a[MAX+1][MAX+1], seen[MAX+1], n;

void bfs(int s) {
int q[MAX], front=0, rear=0, u, v;
q[rear++]=s;
seen[s]=1;
printf("\nThe reachable vertices are: ");
while (front<rear) {
u=q[front++];
for (v=1; v<=n; v++)
if (a[u][v] && !seen[v]) {
seen[v]=1;
q[rear++]=v;
printf("\n%d",v);
}
}
for (v=1; v<=n; v++)
if (!seen[v]) printf("\nThe vertex that is not reachable %d",v);
}

/* Return the number of vertices reached from u. */
int dfs(int u) {
int v,count=1;
seen[u]=1;
for (v=1; v<=n; v++)
if (a[u][v] && !seen[v]) {
printf("\n%d -> %d",u,v);
count+=dfs(v);
}
return count;
}

int main(void) {
int ch,i,j,s;
#ifdef __TURBOC__
clrscr();
#endif
while (1) {
puts("\n1.Create Graph\n2.BFS\n3.Check graph connected or not(DFS)\n4.Exit");
printf("Enter your choice: ");
if (scanf("%d",&ch)!=1 || ch==4) break;
if (ch==1) {
printf("\nEnter the number of vertices of the digraph: ");
if (scanf("%d",&s)!=1) break;
if (s<1 || s>MAX) { puts("Enter 1 to 10 vertices."); continue; }
n=s;
puts("\nEnter the adjacency matrix of the graph:");
for (i=1; i<=n; i++)
for (j=1; j<=n; j++) {
if (scanf("%d",&a[i][j])!=1) return 1;
if (a[i][j]!=0 && a[i][j]!=1) {
puts("Use 0 or 1. Re-enter this value:");
j--;
}
}
continue;
}
if (ch!=2 && ch!=3) { puts("Wrong choice"); continue; }
if (!n) { puts("Create graph first"); continue; }
if (ch==2)
printf("\nEnter the source vertex to find other nodes reachable or not: ");
else printf("\nEnter the source vertex to find the connectivity: ");
if (scanf("%d",&s)!=1) break;
if (s<1 || s>n) { puts("Invalid vertex"); continue; }
for (i=1; i<=n; i++) seen[i]=0;
if (ch==2) bfs(s);
else if (dfs(s)==n) printf("\nGraph is Connected");
else printf("\nGraph is not Connected");
}
return 0;
}
