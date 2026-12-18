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
    if(order==1) printf("%d ",p->key);
    walk(p->left,order);
    if(order==2) printf("%d ",p->key);
    walk(p->right,order);
    if(order==3) printf("%d ",p->key);
}
int found(Node *p,int k){
    while(p && k!=p->key)
        p=k<p->key?p->left:p->right;
    return p!=NULL;
}
int main(void){
    int c,n,k;
    for(;;){
        puts("1 Add N  2 Traverse  3 Search  4 Exit");
        if(scanf("%d",&c)!=1){
            if(scanf("%*s")==EOF) break;
            puts("Invalid choice"); continue;
        }
        if(c==4) break;
        if(c==1){
            puts("Enter N");
            if(scanf("%d",&n)!=1) return 1;
            if(n<0){ puts("Invalid N"); continue; }
            printf("Enter %d integers\n",n);
            while(n--){
                if(scanf("%d",&k)!=1) return 1;
                root=insert(root,k);
            }
        }else if(c==2){
            printf("In   "); walk(root,2); puts("");
            printf("Pre  "); walk(root,1); puts("");
            printf("Post "); walk(root,3); puts("");
        }else if(c==3){
            puts("Search key");
            if(scanf("%d",&k)!=1) return 1;
            puts(found(root,k)?"Found":"Absent");
        }
        else puts("Invalid choice");
    }
    return 0;
}
