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
