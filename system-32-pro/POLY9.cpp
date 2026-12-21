/* Program 9 - Polynomials using circular lists with header nodes */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#ifdef __TURBOC__
#include <conio.h>
#endif

/* Lab uses signed 16-bit results. Use 0xFFFFFFFFUL for 32 bits. */
#define MASK 0xFFFFUL

typedef struct node {
long c;
int x,y,z;
struct node *next;
} Node;

void clearList(Node *h) {
Node *p;
while (h->next != h) {
p = h->next;
h->next = p->next;
free(p);
}
}

/* Append in input order or combine like terms in the sum. */
void attach(Node *h, Node *t, int combine) {
Node *p = h, *q;
while (p->next != h) {
p = p->next;
if (combine && p->x == t->x && p->y == t->y && p->z == t->z) {
if ((t->c > 0 && p->c > LONG_MAX - t->c) ||
(t->c < 0 && p->c < LONG_MIN - t->c)) {
puts("Coefficient too large");
exit(1);
}
p->c += t->c;
return;
}
}
q = (Node *)malloc(sizeof(Node));
if (!q) { puts("Running out of memory"); exit(1); }
*q = *t;
q->next = h;
p->next = q;
}

void readPoly(Node *h) {
Node t;
int i,n;
t.next = NULL;
printf("\nEnter the no of terms in the polynomial:");
if (scanf("%d",&n) != 1 || n < 0) exit(1);
for (i = 0; i < n; i++) {
printf("\n\tEnter the %d term:\n\t\tCoef =",i+1);
if (scanf("%ld",&t.c) != 1) exit(1);
printf("\n\t\tEnter Pow(x) Pow(y) and Pow(z):");
if (scanf("%d%d%d",&t.x,&t.y,&t.z) != 3) exit(1);
if (t.x < 0 || t.y < 0 || t.z < 0) {
puts("Powers must be non-negative.");
i--;
continue;
}
attach(h,&t,0);
}
}

void display(Node *h) {
Node *p;
int first = 1;
for (p = h->next; p != h; p = p->next) {
if (p->c == 0) continue;
if (!first && p->c > 0) printf(" + ");
if (!first && p->c < 0) printf(" ");
printf("%ldx^%dy^%dz^%d",p->c,p->x,p->y,p->z);
first = 0;
}
if (first) printf("0");
}

unsigned long power(unsigned long a, int n) {
unsigned long v = 1;
while (n-- > 0) v *= a;
return v;
}

long evaluate(Node *h) {
long x,y,z;
unsigned long s = 0;
Node *p;
printf("\nEnter the value of x,y and z: ");
if (scanf("%ld%ld%ld",&x,&y,&z) != 3) exit(1);
for (p = h->next; p != h; p = p->next)
s += p->c * power(x,p->x) * power(y,p->y) * power(z,p->z);
s &= MASK;
if (s > MASK/2) return -1L - (long)(MASK-s);
return (long)s;
}

int comesFirst(Node *p, Node *q) {
if (p->x != q->x) return p->x > q->x;
if (p->y != q->y) return p->y > q->y;
return p->z >= q->z;
}

void add(Node *a, Node *b, Node *sum) {
Node *p = a->next, *q = b->next;
while (p != a || q != b) {
if (q == b || (p != a && comesFirst(p,q))) {
attach(sum,p,1);
p = p->next;
} else {
attach(sum,q,1);
q = q->next;
}
}
}

int main(void) {
Node a,b,sum;
int ch;
long result;
#ifdef __TURBOC__
clrscr();
#endif
a.next = &a;
b.next = &b;
sum.next = &sum;
while (1) {
puts("\n~~~Menu~~~");
puts("1.Represent and Evaluate a Polynomial P(x,y,z)");
puts("2.Find the sum of two polynomials POLY1(x,y,z)");
printf("3.Exit\nEnter your choice:");
if (scanf("%d",&ch) != 1 || ch == 3) break;
if (ch == 1) {
puts("\n~~~~Polynomial evaluation P(x,y,z)~~~");
readPoly(&a);
puts("\nRepresentation of Polynomial for evaluation:");
display(&a);
result = evaluate(&a);
printf("\nResult of polynomial evaluation is : %ld\n",result);
} else if (ch == 2) {
puts("\nEnter the POLY1(x,y,z):");
readPoly(&a);
puts("\nPolynomial 1 is:");
display(&a);
puts("\nEnter the POLY2(x,y,z):");
readPoly(&b);
puts("\nPolynomial 2 is:");
display(&b);
puts("\nPolynomial addition result:");
add(&a,&b,&sum);
display(&sum);
} else puts("Invalid choice");
clearList(&a);
clearList(&b);
clearList(&sum);
}
return 0;
}
