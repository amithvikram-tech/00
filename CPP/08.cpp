#include <stdio.h>
#include <stdlib.h>
#define MAX 4
typedef struct Node {
    char ssn[20],name[40],dept[40],job[40],ph[20];
    double sal;
    struct Node *prev,*next;
} Node;
Node *head,*tail;
int count;

void insert(int rear){
    Node *p;
    if(count==MAX){ puts("List is Full!!"); return; }
    p=(Node*)malloc(sizeof *p);
    if(!p) exit(1);
    puts("Enter SSN, Name, Dept, Designation,Sal,Ph.No");
    if(scanf("%19s %39[^\n] %39[^\n] %39[^\n] %lf%19s",
             p->ssn,p->name,p->dept,p->job,&p->sal,p->ph)!=6) exit(1);
    p->prev=rear?tail:NULL;
    p->next=rear?NULL:head;
    if(p->prev) p->prev->next=p; else head=p;
    if(p->next) p->next->prev=p; else tail=p;
    count++;
}
void drop(int rear){
    Node *p=rear?tail:head;
    if(!p){ puts("List is Empty (QUEUE)"); return; }
    if(p->prev) p->prev->next=p->next; else head=p->next;
    if(p->next) p->next->prev=p->prev; else tail=p->prev;
    free(p);
    count--;
    puts(rear?"Last(end) entry is deleted":"Front(first) node is deleted");
}
void display(void){
    Node *p;
    if(!head) puts("No Employee data");
    else{
        puts("----EMPLOYEE DATA----");
        puts("SSN\tNAME\tDEPT\tDESIGNATION\tSAL\t\tPh.NO.");
        for(p=head;p;p=p->next)
            printf("%-7s %-7s %-7s %-15s %-15.15g %s\n",p->ssn,p->name,
                   p->dept,p->job,p->sal,p->ph);
    }
    printf("The no. of nodes in list is: %d\n",count);
}
int choice(void){
    int c;
    printf("Enter your choice: ");
    fflush(stdout);
    return scanf("%d",&c)==1?c:3;
}
void submenu(int mode){
    int c;
    do{
        if(mode==3)
            puts("1.Insert at Front(First)  2.Insert at End(Rear/Last)  3.Exit");
        else puts("1.Delete from Front(First)  2.Delete from End(Rear/Last)  3.Exit");
        c=choice();
        if(c==1 || c==2){
            if(mode==3) insert(c==2); else drop(c==2);
        }else if(c!=3) puts("Invalid choice");
        display();
    }while(c!=3);
}
void queue(void){
    int mode,c;
    for(;;){
        puts("DLL used as Double Ended Queue");
        puts("1.QUEUE-Insert at Rear & Delete from Front");
        puts("2.QUEUE-Insert at Front & Delete from Rear\n3.Exit");
        mode=choice();
        if(mode==3) break;
        if(mode!=1 && mode!=2){ puts("Invalid choice"); continue; }
        do{
            if(mode==1) puts("1.Insert at Rear  2.Delete from Front  3.Exit");
            else puts("1.Insert at Front  2.Delete from Rear  3.Exit");
            c=choice();
            if(c==1) insert(mode==1);
            else if(c==2) drop(mode==2);
            else if(c!=3) puts("Invalid choice");
        }while(c!=3);
    }
    display();
}
int main(void){
    int c,n;
    puts("----------Employee Database-----------");
    for(;;){
        puts("1.Create\n2.Display\n3.Insert\n4.Delete\n5.Queue\n6.Exit");
        printf("Enter your choice: ");
        fflush(stdout);
        if(scanf("%d",&c)!=1 || c==6) break;
        if(c==1){
            printf("How many employees data you want to create:");
            fflush(stdout);
            if(scanf("%d",&n)!=1) break;
            if(n<0 || n>MAX-count){ puts("Invalid count"); continue; }
            while(n--) insert(1);
        }else if(c==2) display();
        else if(c==3 || c==4) submenu(c);
        else if(c==5) queue();
        else puts("Invalid choice");
    }
    while(head){ Node *p=head; head=p->next; free(p); }
    return 0;
}
