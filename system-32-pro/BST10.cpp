/* Program 10 - Binary Search Tree */
#include <stdio.h>
#include <stdlib.h>
#ifdef __TURBOC__
#include <conio.h>
#endif

typedef struct node {
int data;
struct node *left, *right;
} Node;

Node *insert(Node *p, int x) {
if (p == NULL) {
p = (Node *)malloc(sizeof(Node));
if (!p) { puts("Out of memory"); exit(1); }
p->data = x;
p->left = p->right = NULL;
}
else if (x < p->data) p->left = insert(p->left,x);
else p->right = insert(p->right,x);
return p;
}

/* Print before, between or after the two recursive calls. */
void traverse(Node *p, int ch) {
if (!p) return;
if (ch == 2) printf("%d\n",p->data);
traverse(p->left,ch);
if (ch == 3) printf("%d\n",p->data);
traverse(p->right,ch);
if (ch == 4) printf("%d\n",p->data);
}

int search(Node *p, int key) {
while (p && p->data != key)
p = key < p->data ? p->left : p->right;
return p != NULL;
}

void freeTree(Node *p) {
if (!p) return;
freeTree(p->left);
freeTree(p->right);
free(p);
}

int main(void) {
Node *root = NULL;
int ch,n,i,x;
#ifdef __TURBOC__
clrscr();
#endif
while (1) {
puts("\n...BST MENU...\n1.Construct BST");
puts("2.Preorder(DLR)\n3.Inorder(LDR)\n4.Postorder(LRD)");
puts("5.Search an Element\n6.Exit");
printf("Enter the choice:");
if (scanf("%d",&ch) != 1 || ch == 6) break;
if (ch == 1) {
puts("\nEnter the number of elements:");
if (scanf("%d",&n) != 1) break;
if (n < 0) { puts("Invalid count"); continue; }
puts("\nEnter the elements to be inserted in the tree");
for (i = 0; i < n; i++) {
if (scanf("%d",&x) != 1) break;
root = insert(root,x);
}
if (i != n) break;
puts("\nTree Constructed Sucessfully!!!");
}
else if (ch >= 2 && ch <= 4) traverse(root,ch);
else if (ch == 5) {
if (!root) { printf("\nList is Empty"); continue; }
printf("\nEnter the element:");
if (scanf("%d",&x) != 1) break;
if (search(root,x)) puts("\nKey is found");
else printf("\nKey Not found");
}
else printf("\nWrong Choice");
}
freeTree(root);
return 0;
}
