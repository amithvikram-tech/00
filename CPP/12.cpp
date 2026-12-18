#include <stdio.h>
#define MAX 100
typedef struct {
    int id;
    char name[32];
} Emp;
Emp table[MAX];
int m;

void insert(Emp e){
    int i,h;
    if(e.id<1000 || e.id>9999){
        puts("Need a 4-digit key"); return;
    }
    h=e.id%m;
    for(i=0;i<m;i++){
        int j=(h+i)%m;
        if(table[j].id==e.id){
            puts("Duplicate"); return;
        }
        if(!table[j].id){
            table[j]=e;
            printf("Slot %02d\n",j);
            return;
        }
    }
    puts("Full");
}
void display(void){
    int i;
    for(i=0;i<m;i++)
        if(table[i].id)
            printf("%02d %d %s\n",i,table[i].id,
                   table[i].name);
}
int main(void){
    Emp e; int c;
    puts("Table size m (1-100)");
    if(scanf("%d",&m)!=1 || m<1 || m>MAX) return 1;
    for(;;){
        puts("1 Insert ID Name  2 Show  3 Exit");
        if(scanf("%d",&c)!=1){
            if(scanf("%*s")==EOF) break;
            puts("Invalid choice"); continue;
        }
        if(c==3) break;
        if(c==1){
            puts("4-digit ID and name");
            if(scanf("%d%31s",&e.id,e.name)!=2) break;
            insert(e);
        }else if(c==2) display();
        else puts("Invalid choice");
    }
    return 0;
}
