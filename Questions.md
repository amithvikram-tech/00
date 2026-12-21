# B24CS306L lab questions and solutions

Questions are transcribed with spelling and formatting cleaned up. The screenshots show parts of interactive runs. The practice files connect those steps and add exits. The .txt transcripts show what you type alongside the prompts. The .out files contain only program output, so inline prompts can run together when input is redirected.

## 06  Circular queue of characters

Manual PDF pages 28-31

Develop a menu-driven C program for a circular queue of characters implemented using an array of maximum size MAX. Use a separate function for each queue operation.  
a. Insert an element into the circular queue.  
b. Delete an element from the circular queue.  
c. Demonstrate overflow and underflow.  
d. Display the status of the circular queue.  
e. Exit.

[Open C](C/06.c) · [Open C++](CPP/06.cpp)

Choose 1 and enter 20, then choose 1 and enter 30. Each insertion stores the first character of one token. The rest of that token is discarded so it cannot affect the next menu choice. MAX is 5.

[Interactive run](Samples/06.txt) · [06.in](Samples/06.in) · [06.out](Samples/06.out)

~~~c
#include <stdio.h>
#include <ctype.h>
#define MAX 5
char q[MAX];
int front,count;

void insert(char item){
    if(count==MAX){ puts("Circular Queue overflow:"); return; }
    q[(front+count)%MAX]=item;
    count++;
}
void deleteq(void){
    if(!count){ puts("Circular Queue underflow"); return; }
    printf("Item deleted=%c\n",q[front]);
    front=(front+1)%MAX;
    count--;
}
void display(void){
    int i;
    if(!count){ puts("Circular Queue is empty"); return; }
    puts("Contents of Circular Queue:");
    for(i=0;i<count;i++)
        printf("%c%c",q[(front+i)%MAX],i+1<count?'\t':'\n');
}
int main(void){
    int choice,ch;
    char item;
    for(;;){
        puts("...MENU...\n1.Insert into Circular Queue");
        puts("2.Delete from Circular Queue");
        puts("3.Display Circular Queue Contents\n4.Exit");
        puts("Enter Your Choice:");
        if(scanf("%d",&choice)!=1){
            if(scanf("%*s")==EOF) break;
            puts("Invalid Choice");
            continue;
        }
        if(choice==4) break;
        if(choice==1){
            printf("\nEnter the item to be inserted:");
            fflush(stdout);
            if(scanf(" %c",&item)!=1) break;
            /* Only the first character of this token is an item. */
            do ch=getchar(); while(ch!=EOF && !isspace(ch));
            puts("");
            insert(item);
        }else if(choice==2) deleteq();
        else if(choice!=3){ puts("Invalid Choice"); continue; }
        display();
    }
    return 0;
}
~~~

## 07  Student records on a singly linked list

Manual PDF pages 32-40

Develop a menu-driven C program using suitable functions for a singly linked list (SLL) of students. Store USN, name, branch, semester and phone number.  
a. Create a list of N students by front insertion.  
b. Display the list and count its nodes.  
c. Insert and delete at the end of the list.  
d. Insert and delete at the front to demonstrate a stack.  
e. Exit.

[Open C](C/07.c) · [Open C++](CPP/07.cpp)

Enter each field on a separate line. The list holds four records. Option 5 uses the front as the top of the stack. Phone numbers are text so that 0987654321 and 6789012345 survive unchanged. The fourth student is reconstructed from the partial screenshot.

[Interactive run](Samples/07.txt) · [07.in](Samples/07.in) · [07.out](Samples/07.out)

~~~c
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
~~~

## 08  Employee records on a doubly linked list

Manual PDF pages 41-52

Develop a menu-driven C program using suitable functions for a doubly linked list (DLL) of employees. Store SSN, name, department, designation, salary and phone number.  
a. Create a list of N employees by end insertion.  
b. Display the list and count its nodes.  
c. Insert and delete at the end.  
d. Insert and delete at the front.  
e. Demonstrate using this DLL as a double-ended queue.  
f. Exit.

[Open C](C/08.c) · [Open C++](CPP/08.cpp)

Enter each field on a separate line. Option 5 offers both queue directions. The four-node limit applies to every insertion. SSNs and phones retain leading zeros. Multiword designations work. The printed salaries in the manual overflowed a signed 16-bit integer.

[Interactive run](Samples/08.txt) · [08.in](Samples/08.in) · [08.out](Samples/08.out)

~~~c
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
~~~

## 09  Polynomials on circular lists

Manual PDF pages 53-61

Develop a C program using singly circular linked lists with header nodes. Use suitable functions for each operation.  
a. Represent and evaluate P(x,y,z) = 6x^2y^2z - 4yz^5 + 3x^3yz + 2xy^5z - 2xyz^3.  
b. Add POLY1(x,y,z) and POLY2(x,y,z) and store the result in POLYSUM(x,y,z).

[Open C](C/09.c) · [Open C++](CPP/09.cpp)

Enter a term count, then the coefficient and the powers of x, y and z for each term. The screenshot uses a different polynomial from the question. At (3,3,5) it gives 13,061,250. The printed 19,586 is the remainder modulo 65,536. The question example uses (1,1,1).

[Interactive run](Samples/09.txt) · [09.in](Samples/09.in) · [09.out](Samples/09.out)

[Interactive run](Samples/09-question.txt) · [09-question.in](Samples/09-question.in) · [09-question.out](Samples/09-question.out)

~~~c
#include <stdio.h>
#include <stdlib.h>

typedef struct Term {
    double c;
    int x,y,z;
    struct Term *next;
} Term;

void init(Term *h){
    h->next=h;
}
void add(Term *h,double c,int x,int y,int z){
    Term *p=h,*t;
    if(c==0) return;
    while(p->next!=h){
        t=p->next;
        if(t->x==x && t->y==y && t->z==z){
            t->c+=c;
            if(t->c==0){
                p->next=t->next;
                free(t);
            }
            return;
        }
        p=t;
    }
    t=(Term*)malloc(sizeof *t);
    if(!t) exit(1);
    t->c=c; t->x=x; t->y=y; t->z=z;
    t->next=h; p->next=t;
}
double power(double a,int n){
    double v=1;
    while(n){
        if(n%2) v*=a;
        n/=2;
        if(n) a*=a;
    }
    return v;
}
double eval(Term *h,double x,double y,double z){
    double total=0;
    Term *t;
    for(t=h->next;t!=h;t=t->next)
        total+=t->c*power(x,t->x)*power(y,t->y)*power(z,t->z);
    return total;
}
void readPoly(Term *h){
    int n,x,y,z;
    double c;
    int i;
    printf("Enter the no of terms in the polynomial:");
    fflush(stdout);
    if(scanf("%d",&n)!=1 || n<0) exit(1);
    for(i=0;i<n;i++){
        printf("\n\tEnter the %d term:\n\t\tCoef =",i+1);
        fflush(stdout);
        if(scanf("%lf",&c)!=1) exit(1);
        printf("\n\t\tEnter Pow(x) Pow(y) and Pow(z):");
        fflush(stdout);
        if(scanf("%d%d%d",&x,&y,&z)!=3 || x<0 || y<0 || z<0) exit(1);
        add(h,c,x,y,z);
    }
}
void accumulate(Term *sum,Term *h){
    Term *t;
    for(t=h->next;t!=h;t=t->next)
        add(sum,t->c,t->x,t->y,t->z);
}
void show(Term *h){
    Term *t;
    if(h->next==h) printf("0");
    for(t=h->next;t!=h;t=t->next){
        if(t!=h->next) printf(t->c<0?" - ":" + ");
        else if(t->c<0) printf("-");
        printf("%.15gx^%dy^%dz^%d",t->c<0?-t->c:t->c,t->x,t->y,t->z);
    }
    puts("");
}
void clearPoly(Term *h){
    while(h->next!=h){
        Term *t=h->next;
        h->next=t->next;
        free(t);
    }
}
int main(void){
    Term a,b,sum;
    double x,y,z;
    int c;
    init(&a); init(&b); init(&sum);
    for(;;){
        puts("~~~Menu~~~\n1.Represent and Evaluate a Polynomial P(x,y,z)");
        puts("2.Find the sum of two polynomials POLY1(x,y,z)");
        printf("3.Exit\nEnter your choice:");
        fflush(stdout);
        if(scanf("%d",&c)!=1 || c==3) break;
        if(c==1){
            puts("~~~~Polynomial evaluation P(x,y,z)~~~");
            readPoly(&a);
            puts("Representation of Polynomial for evaluation:");
            show(&a);
            printf("Enter the value of x,y and z: ");
            fflush(stdout);
            if(scanf("%lf%lf%lf",&x,&y,&z)!=3) return 1;
            printf("Result of polynomial evaluation is : %.15g\n",eval(&a,x,y,z));
        }else if(c==2){
            puts("Enter the POLY1(x,y,z):"); readPoly(&a);
            puts("Polynomial 1 is:"); show(&a);
            puts("Enter the POLY2(x,y,z):"); readPoly(&b);
            puts("Polynomial 2 is:"); show(&b);
            accumulate(&sum,&b); accumulate(&sum,&a);
            puts("Polynomial addition result:"); show(&sum);
        }else puts("Invalid choice");
        clearPoly(&a); clearPoly(&b); clearPoly(&sum);
    }
    return 0;
}
~~~

## 10  Binary search tree

Manual PDF pages 62-67

Develop a menu-driven C program for a binary search tree (BST) of integers.  
a. Construct a BST using the N integers 6, 9, 5, 2, 8, 15, 24, 14, 7, 8, 5, 2.  
b. Traverse the tree in inorder, preorder and postorder.  
c. Search for a given key and report whether it was found.  
d. Exit.

[Open C](C/10.c) · [Open C++](CPP/10.cpp)

Enter the count before the keys. Equal keys go right. The screenshot uses 1, 2, 3. Run the question file in a fresh process for the specified twelve keys. Menu options 2, 3 and 4 print one key per line.

[Interactive run](Samples/10.txt) · [10.in](Samples/10.in) · [10.out](Samples/10.out)

[Interactive run](Samples/10-question.txt) · [10-question.in](Samples/10-question.in) · [10-question.out](Samples/10-question.out)

~~~c
#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int key; struct Node *left,*right;
} Node;
Node *root;
Node *insert(Node *p,int k){
    if(!p){
        p=(Node*)malloc(sizeof *p);
        if(!p) exit(1);
        p->key=k; p->left=p->right=NULL;
    }else if(k<p->key) p->left=insert(p->left,k);
    else p->right=insert(p->right,k);
    return p;
}
void walk(Node *p,int order){
    if(!p) return;
    if(order==1) printf("%d\n",p->key);
    walk(p->left,order);
    if(order==2) printf("%d\n",p->key);
    walk(p->right,order);
    if(order==3) printf("%d\n",p->key);
}
int found(Node *p,int k){
    while(p && k!=p->key)
        p=k<p->key?p->left:p->right;
    return p!=NULL;
}
void clearTree(Node *p){
    if(!p) return;
    clearTree(p->left); clearTree(p->right);
    free(p);
}
int main(void){
    int c,n,k;
    for(;;){
        puts("\n...BST MENU...\n1.Construct BST\n2.Preorder(DLR)");
        puts("3.Inorder(LDR)\n4.Postorder(LRD)\n5.Search an Element");
        printf("6.Exit\nEnter the choice:");
        fflush(stdout);
        if(scanf("%d",&c)!=1 || c==6) break;
        if(c==1){
            puts("Enter the number of elements:");
            if(scanf("%d",&n)!=1) break;
            if(n<0){ puts("Invalid N"); continue; }
            puts("Enter the elements to be inserted in the tree");
            while(n--){
                if(scanf("%d",&k)!=1) return 1;
                root=insert(root,k);
            }
            puts("Tree Constructed Successfully!!!");
        }else if(c>=2 && c<=5){
            if(!root){ puts("Tree is Empty"); continue; }
            if(c<5) walk(root,c-1);
            else{
                printf("\nEnter the element:");
                fflush(stdout);
                if(scanf("%d",&k)!=1) break;
                puts(found(root,k)?"Key is found":"Key Not found");
            }
        }else puts("Wrong Choice");
    }
    clearTree(root);
    return 0;
}
~~~

## 11  Reachability in a directed graph

Manual PDF pages 68-71

Develop a C program for a graph G of cities.  
a. Create a graph of N cities using an adjacency matrix.  
b. Print all nodes reachable from a given starting node in a directed graph using DFS or BFS.

[Open C](C/11.c) · [Open C++](CPP/11.cpp)

Cities are numbered from 1 to N. Row i, column j means an edge from i to j. BFS lists the other reachable cities. DFS prints discovery edges. As in the manual, Connected means every vertex can be reached from the chosen source. This does not test strong connectivity.

[Interactive run](Samples/11.txt) · [11.in](Samples/11.in) · [11.out](Samples/11.out)

~~~c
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
~~~

## 12  Employee hashing with linear probing

Manual PDF pages 71-73

A file F contains N employee records uniquely identified by four-digit integer keys in K. Store F in memory using a hash table HT with m locations. L is the set of two-digit integer addresses of those locations.  
Write a C program to map keys in K to addresses in L using the remainder method H(k) = k mod m. Resolve collisions by linear probing.

[Open C](C/12.c) · [Open C++](CPP/12.cpp)

The manual fixes m at 100. Choose 1, enter the ID and then the name. Choose 2 to display occupied slots. Slot 99 wraps to 0. A duplicate ID is rejected. The search stops after 100 probes.

[Interactive run](Samples/12.txt) · [12.in](Samples/12.in) · [12.out](Samples/12.out)

~~~c
#include <stdio.h>
#define MAX 100
typedef struct {
    int id;
    char name[32];
} Emp;
Emp table[MAX];

void insert(Emp e){
    int i,h;
    if(e.id<1000 || e.id>9999){
        puts("Need a 4-digit key"); return;
    }
    h=e.id%MAX;
    for(i=0;i<MAX;i++){
        int j=(h+i)%MAX;
        if(table[j].id==e.id){
            puts("Duplicate"); return;
        }
        if(!table[j].id){
            table[j]=e;
            return;
        }
    }
    puts("Hash table full");
}
void display(void){
    int i;
    for(i=0;i<MAX;i++)
        if(table[i].id)
            printf("%d\t %d\t %s\n",i,table[i].id,
                   table[i].name);
}
int main(void){
    Emp e; int c;
    for(;;){
        puts("....HASH FUNCTION MENU....\n1.Insert\n2.Display\n3.Exit");
        printf("Enter the choice:");
        fflush(stdout);
        if(scanf("%d",&c)!=1 || c==3) break;
        if(c==1){
            printf("Enter Employee Id:");
            fflush(stdout);
            if(scanf("%d",&e.id)!=1) break;
            printf("Enter Employee Name:");
            fflush(stdout);
            if(scanf(" %31[^\n]",e.name)!=1) break;
            insert(e);
        }else if(c==2){
            puts("Contents of hash table\nH_Value\t Emp_id\t Emp_name");
            display();
        }else puts("Invalid choice");
    }
    return 0;
}
~~~

