#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    char id[16],name[32],dept[16],job[24],ph[16];
    double sal; struct Node *prev,*next;
} Node;
Node *head,*tail;
void add(int end){
    Node *p=(Node*)malloc(sizeof *p);
    if(!p) exit(1);
    puts("SSN Name Dept Job Salary Phone");
    if(scanf("%15s%31s%15s%23s%lf%15s",p->id,p->name,
       p->dept,p->job,&p->sal,p->ph)!=6) exit(1);
    p->prev=end?tail:NULL; p->next=end?NULL:head;
    if(p->prev) p->prev->next=p; else head=p;
    if(p->next) p->next->prev=p; else tail=p;
}
void drop(int end){
    Node *p=end?tail:head;
    if(!p){ puts("Empty"); return; }
    if(p->prev) p->prev->next=p->next; else head=p->next;
    if(p->next) p->next->prev=p->prev; else tail=p->prev;
    puts(p->id); free(p);
}
void show(void){
    Node *p=head; int n=0;
    for(;p;p=p->next,n++)
        printf("%s %s %s %s %.2f %s\n",p->id,p->name,
               p->dept,p->job,p->sal,p->ph);
    printf("Count %d\n",n);
}
int main(void){
    int c,n;
    for(;;){
        puts("1 Build N  2 Show  3 +End  4 -End");
        puts("5 +Front  6 -Front  7 Exit");
        if(scanf("%d",&c)!=1){
            if(scanf("%*s")==EOF) break;
            puts("Invalid choice"); continue;
        }
        if(c==7) break;
        if(c==1){
            puts("Enter N");
            if(scanf("%d",&n)!=1) return 1;
            if(n<0){ puts("Invalid N"); continue; }
            while(n--) add(1);
        }else if(c==2) show();
        else if(c==3 || c==5) add(c==3);
        else if(c==4 || c==6) drop(c==4);
        else puts("Invalid choice");
    }
    return 0;
}
