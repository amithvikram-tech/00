#include <stdio.h>
#include <stdlib.h>
#define MAX 4
typedef struct Node {
    char usn[20],name[40],branch[20],ph[20];
    int sem;
    struct Node *next;
} Node;
Node *head;
int count;

void insert(int rear){
    Node **link=&head,*p;
    if(count==MAX){ puts(rear?"List is full":"List is full / Overflow!!"); return; }
    p=(Node*)malloc(sizeof *p);
    if(!p) exit(1);
    puts("Enter USN,Name,Branch,Sem & Phno:");
    if(scanf("%19s %39[^\n] %19s%d%19s",p->usn,p->name,
             p->branch,&p->sem,p->ph)!=5) exit(1);
    if(rear) while(*link) link=&(*link)->next;
    p->next=*link;
    *link=p;
    count++;
}
void drop(int rear){
    Node **link=&head,*p;
    if(!head){ puts("List is Empty/Underflow of Stack"); return; }
    if(rear) while((*link)->next) link=&(*link)->next;
    p=*link;
    *link=p->next;
    free(p);
    count--;
    puts(rear?"Rear End(Last) node is deleted":
              "Front End(first) node is deleted");
}
void display(void){
    Node *p;
    if(!head) puts("No Students Data");
    else{
        puts("-----STUDENT DATA-----\nUSN\tNAME\tBRANCH\tSEM\tPh.No.");
        for(p=head;p;p=p->next)
            printf("%s\t%s\t%s\t%d\t%s\n",p->usn,p->name,
                   p->branch,p->sem,p->ph);
    }
    printf("The No.of nodes in the list is:%d\n",count);
}
void submenu(int mode){
    int c;
    do{
        if(mode==3){
            puts("------SLL MENU-----\n1.Insert at Front End(First)");
            puts("2.Insert at Rear End(Last)");
        }else if(mode==4)
            puts("1.Delete from Front End(First)\n2.Delete from End(Last)");
        else puts("...SLL used as Stack...\n1.Insert at Front(PUSH)"
                  "\n2.Delete from Front(POP)");
        puts("3.Exit");
        printf(mode==3?"3.Enter your Choice:":"Enter your choice: ");
        fflush(stdout);
        if(scanf("%d",&c)!=1) return;
        if(c==1 || c==2){
            if(mode==5){
                if(c==1) insert(0); else drop(0);
            }else if(mode==3) insert(c==2);
            else drop(c==2);
        }else if(c!=3) puts("Invalid choice");
        display();
    }while(c!=3);
}
int main(void){
    int c,n;
    puts("*----------Student Database-----------*");
    for(;;){
        puts("1.Create 2.Display 3.Insert 4.Delete 5.Stack 6.Exit");
        printf("Enter your choice:");
        fflush(stdout);
        if(scanf("%d",&c)!=1 || c==6) break;
        if(c==1){
            puts("How many student data you want to create:");
            if(scanf("%d",&n)!=1) break;
            if(n<0 || n>MAX-count){ puts("Invalid count"); continue; }
            while(n--) insert(0);
        }else if(c==2) display();
        else if(c>=3 && c<=5) submenu(c);
        else puts("Invalid choice");
    }
    while(head){ Node *p=head; head=p->next; free(p); }
    return 0;
}
