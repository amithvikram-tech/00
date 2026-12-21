// Program 8 - Employee doubly linked list and double-ended queue
#include <stdio.h>
#include <stdlib.h>
#define MAX 4

typedef struct Node {
int ssn, salary;
char name[40], dept[40], designation[40], phone[20];
struct Node *prev, *next;
} Node;

Node *head = NULL, *tail = NULL;
int count = 0;

// Use double quotes for fields with spaces, e.g. "Team Lead".
int readText(char *s) {
return scanf(" \"%39[^\"]\"", s) == 1 || scanf("%39s", s) == 1;
}

void insert(int rear) {
if (count == MAX) { puts("List is full (Overflow)"); return; }
Node e = Node();
printf("SSN Name Dept Designation Salary Phone: ");
if (scanf("%d", &e.ssn) != 1 || !readText(e.name) || !readText(e.dept) ||
!readText(e.designation) || scanf("%d %19s", &e.salary, e.phone) != 2) {
puts("Invalid employee record");
return;
}
Node *p = (Node*)malloc(sizeof *p);
if (!p) { puts("Out of memory"); return; }
*p = e;
if (!head) head = tail = p;
else if (rear) {
p->prev = tail;
tail->next = p;
tail = p;
} else {
p->next = head;
head->prev = p;
head = p;
}
++count;
}

void removeNode(int rear) {
if (!head) { puts("List is empty (Underflow)"); return; }
Node *p = rear ? tail : head;
if (head == tail) head = tail = NULL;
else if (rear) {
tail = tail->prev;
tail->next = NULL;
} else {
head = head->next;
head->prev = NULL;
}
printf("Deleted: %s\n", p->name);
free(p);
--count;
}

void display(void) {
if (head) puts("SSN  Name         Dept      Designation     Salary  Phone");
else puts("No employee records");
for (Node *p = head; p; p = p->next)
printf("%-4d %-12s %-9s %-15s %-7d %s\n", p->ssn, p->name, p->dept,
p->designation, p->salary, p->phone);
printf("Nodes: %d\n", count);
}

void menu(int choice) {
int op;
while (1) {
if (choice == 5)
puts("Deque: 1.Insert front 2.Insert rear 3.Delete front 4.Delete rear 5.Back");
else
printf("%s: 1.Front 2.Rear 3.Back\n", choice == 3 ? "Insert" : "Delete");
printf("Choice: ");
int back = choice == 5 ? 5 : 3;
if (scanf("%d", &op) != 1 || op == back) return;
if (op < 1 || op > back) { puts("Invalid choice"); continue; }
if (choice == 4) op += 2;  // Match the two delete options in the deque menu
if (op <= 2) insert(op == 2);
else removeNode(op == 4);
display();
}
}

int main(void) {
int ch, n;
while (1) {
printf("\n1.Create 2.Display 3.Insert 4.Delete 5.Queue 6.Exit\nChoice: ");
if (scanf("%d", &ch) != 1 || ch == 6) break;
if (ch == 1) {
printf("Number of employees: ");
if (scanf("%d", &n) != 1) break;
if (n < 1 || n > MAX - count)
printf("Invalid count. Free slots: %d\n", MAX - count);
else
for (int i = 0; i < n; ++i) insert(1); // Create at rear
} else if (ch == 2) display();
else if (ch >= 3 && ch <= 5) menu(ch);
else puts("Invalid choice");
}
while (head) {
Node *p = head;
head = head->next;
free(p);
}
return 0;
}
