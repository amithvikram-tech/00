// Program 7 - Student records using a singly linked list
#include <stdio.h>
#include <stdlib.h>
#define MAX 4

typedef struct Node {
char usn[20], name[40], branch[16], phone[20];
int sem;
struct Node *next;
} Node;

Node *head = NULL;
int total = 0;

void insert(int rear) {
if (total == MAX) {
puts("List is full (Overflow)");
return;
}
Node s = Node();
printf("USN Name Branch Sem Phone: ");
if (scanf("%19s", s.usn) != 1) return;
// A name with spaces can be entered as "Asha Rao".
if (scanf(" \"%39[^\"]\"", s.name) != 1 && scanf("%39s", s.name) != 1) return;
if (scanf("%15s %d %19s", s.branch, &s.sem, s.phone) != 3) {
puts("Invalid student record");
return;
}
Node *n = (Node*)malloc(sizeof *n);
if (!n) { puts("Out of memory"); return; }
*n = s;
if (rear && head) {
Node *p = head;
while (p->next) p = p->next;
p->next = n;
} else {
n->next = head;
head = n;
}
++total;
}

void removeNode(int rear) {
if (!head) {
puts("List is empty (Underflow)");
return;
}
Node *p = head, *prev = NULL;
while (rear && p->next) {
prev = p;
p = p->next;
}
if (prev) prev->next = NULL;
else head = p->next;
printf("Deleted: %s\n", p->name);
free(p);
--total;
}

void display(void) {
if (head) puts("USN\tName\tBranch\tSem\tPhone");
else puts("No student records");
for (Node *p = head; p; p = p->next)
printf("%s\t%s\t%s\t%d\t%s\n", p->usn, p->name, p->branch, p->sem, p->phone);
printf("Nodes: %d\n", total);
}

int main(void) {
int ch, op, n;
while (1) {
printf("\n1.Create 2.Display 3.Insert 4.Delete 5.Stack 6.Exit\nChoice: ");
if (scanf("%d", &ch) != 1 || ch == 6) break;
if (ch == 1) {
printf("Number of students: ");
if (scanf("%d", &n) != 1) break;
if (n < 1 || n > MAX - total)
printf("Invalid count. Free slots: %d\n", MAX - total);
else
for (int i = 0; i < n; ++i) insert(0);
} else if (ch == 2) display();
else if (ch >= 3 && ch <= 5) {
while (1) {
if (ch == 5) puts("Stack: 1.Push 2.Pop 3.Back");
else printf("%s: 1.Front 2.Rear 3.Back\n", ch == 3 ? "Insert" : "Delete");
printf("Choice: ");
if (scanf("%d", &op) != 1 || op == 3) break;
if (op != 1 && op != 2) { puts("Invalid choice"); continue; }
if (ch == 3) insert(op == 2);
else if (ch == 4) removeNode(op == 2);
else if (op == 1) insert(0);  // Push at front
else removeNode(0);           // Pop from front
display();
}
} else puts("Invalid choice");
}
while (head) {
Node *p = head;
head = head->next;
free(p);
}
return 0;
}
