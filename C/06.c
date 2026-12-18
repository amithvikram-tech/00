#include <stdio.h>
#include <ctype.h>
#define MAX 5
char q[MAX];
int front,count;

void insert(int x){
    q[(front+count)%MAX]=(char)x;
    count++;
}
void removeQ(void){
    if(!count){ puts("Underflow"); return; }
    printf("Deleted %c\n",q[front]);
    front=(front+1)%MAX;
    count--;
}
void display(void){
    int i;
    printf("Count %d | ",count);
    for(i=0;i<count;i++)
        printf("%c ",q[(front+i)%MAX]);
    puts("");
}
int main(void){
    int x; char c;
    for(;;){
        puts("1 Add  2 Delete  3 Show  4 Exit");
        if(scanf(" %c",&c)!=1 || c=='4') break;
        if(c=='1'){
            int full=0;
            puts("Enter character(s) without spaces");
            do x=getchar(); while(isspace(x));
            while(x!=EOF && !isspace(x)){
                if(count<MAX) insert(x);
                else full=1;
                x=getchar();
            }
            if(full) puts("Overflow: extra ignored");
            display();
        }else if(c=='2') removeQ();
        else if(c=='3') display();
        else puts("Invalid choice");
    }
    return 0;
}
