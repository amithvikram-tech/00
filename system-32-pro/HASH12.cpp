/* Program 12 - Employee hash table with linear probing */
#include <stdio.h>
#ifdef __TURBOC__
#include <conio.h>
#endif
#define SIZE 100

typedef struct {
long id;
char name[20];
} Employee;

Employee table[SIZE]; /* An empty name marks a free slot. */

void insert(Employee e) {
int i, pos;
pos = (int)(e.id % SIZE);
for (i = 0; i < SIZE; i++) {
if (!table[pos].name[0]) {
table[pos] = e;
return;
}
pos = (pos + 1) % SIZE;
}
puts("Hash table full");
}

void display(void) {
int i;
puts("Contents of hash table");
puts("H_Value\t Emp_id\t Emp_name");
for (i = 0; i < SIZE; i++)
if (table[i].name[0])
printf("%d\t %ld\t %s\n",i,table[i].id,table[i].name);
putchar('\n');
}

int main(void) {
Employee e;
int ch, c;
#ifdef __TURBOC__
clrscr();
#endif
while (1) {
puts("....HASH FUNCTION MENU....");
puts("1.Insert\n2.Display\n3.Exit");
printf("Enter the choice:");
if (scanf("%d",&ch) != 1 || ch == 3) break;
if (ch == 1) {
printf("Enter Employee Id:");
if (scanf("%ld",&e.id) != 1) break;
if (e.id < 0) { puts("Invalid employee ID"); continue; }
printf("Enter Employee Name:");
if (scanf(" %19[^\r\n]",e.name) != 1) break;
c = getchar();
if (c == '\r') c = getchar();
if (c != '\n' && c != EOF) {
while (c != '\n' && c != EOF) c = getchar();
puts("Name too long. Use up to 19 characters.");
continue;
}
insert(e);
}
else if (ch == 2) display();
else puts("Invalid choice");
}
return 0;
}
