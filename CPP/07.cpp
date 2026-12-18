#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    char usn[16],name[32],branch[16],ph[16];
    int sem; struct Node *next;
} Node;
Node *head;
void change(int end,int add){
    Node **link=&head,*p;
    if(end)
        while(*link && (add || (*link)->next))
            link=&(*link)->next;
    if(add){
        p=(Node*)malloc(sizeof *p);
        if(!p) exit(1);
        puts("USN Name Branch Sem Phone");
        if(scanf("%15s%31s%15s%d%15s",p->usn,p->name,
           p->branch,&p->sem,p->ph)!=5) exit(1);
        p->next=*link; *link=p;
    }else if((p=*link)!=NULL){
        puts(p->usn); *link=p->next; free(p);
    }else puts("Empty");
}
void show(void){
    Node *p=head; int n=0;
    for(;p;p=p->next,n++)
        printf("%s %s %s %d %s\n",p->usn,p->name,
               p->branch,p->sem,p->ph);
    printf("Count %d\n",n);
}
int main(void){
    int c,n;
    for(;;){
        puts("1 Build N  2 Show  3 +End  4 -End");
        puts("5 Push  6 Pop  7 Exit");
        if(scanf("%d",&c)!=1){
            if(scanf("%*s")==EOF) break;
            puts("Invalid choice"); continue;
        }
        if(c==7) break;
        if(c==1){
            puts("Enter N");
            if(scanf("%d",&n)!=1) return 1;
            if(n<0){ puts("Invalid N"); continue; }
            while(n--) change(0,1);
        }else if(c==2) show();
        else if(c>=3 && c<=6) change(c<5,c%2);
        else puts("Invalid choice");
    }
    return 0;
}
