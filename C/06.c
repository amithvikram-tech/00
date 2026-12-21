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
