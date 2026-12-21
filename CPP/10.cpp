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
