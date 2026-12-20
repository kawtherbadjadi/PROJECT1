#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
int top;
int array[50];
} Stack;


void initStack(Stack *s) {
s->top = -1;
}


bool isEmpty(Stack *s) {
return (s->top == -1);
}


void push(Stack *s, int disk) {
if (s->top >= 49) {
printf("Error: Stack overflow\n");
return;
}
s->top = s->top + 1;
s->array[s->top] = disk;
}


int pop(Stack *s) {
if (isEmpty(s)) {
return -1;
}
int disk = s->array[s->top];
s->top = s->top - 1;
return disk;
}

// Task 3
void displayTowers(Stack *A, Stack *B, Stack *C) {
char rods[3] = {'A', 'B', 'C'};
Stack *s[3] = {A, B, C};

printf("--- Etat des tours ---\n");
for (int i = 0; i < 3; i++) {
    printf("%c : ", rods[i]);
    for (int j = 0; j <= s[i]->top; j++) {
        for (int k = 0; k < s[i]->array[j]; k++) {
            printf("=");
        }
        printf(" ");
    }
    printf("\n");
}
printf("----------------------\n");
}
// Task 2

void moveBetween(Stack *s1, Stack *s2, char name1, char name2, int afficher) {
if (isEmpty(s1)) {
int disk2 = pop(s2);
push(s1, disk2);
if (afficher)
printf("Move disk %d from %c -> %c\n", disk2, name2, name1);
} else if (isEmpty(s2)) {
int disk1 = pop(s1);
push(s2, disk1);
if (afficher)
printf("Move disk %d from %c -> %c\n", disk1, name1, name2);
} else {
int disk1 = pop(s1);
int disk2 = pop(s2);
if (disk1 > disk2) {
push(s1, disk1);
push(s1, disk2);
if (afficher)
printf("Move disk %d from %c -> %c\n", disk2, name2, name1);
} else {
push(s2, disk2);
push(s2, disk1);
if (afficher)
printf("Move disk %d from %c -> %c\n", disk1, name1, name2);
}
}
}


void hanoiIterative(int n, int afficher, int showBoard) {
Stack src, aux, des;
initStack(&src);
initStack(&aux);
initStack(&des);

char s = 'A', a = 'B', d = 'C';
bool swapped = false;


if (n % 2 == 0) {
    char temp = d;
    d = a;
    a = temp;
    swapped = true;
}

for (int i = n; i >= 1; i--) {
    push(&src, i);
}

if (afficher && showBoard) {
    if (!swapped) displayTowers(&src, &aux, &des);
    else          displayTowers(&src, &des, &aux);
}

int totalMoves = 1;
for (int k = 0; k < n; k++) {
    totalMoves = totalMoves * 2;
}
totalMoves = totalMoves - 1;

for (int i = 1; i <= totalMoves; i++) {
    if (i % 3 == 1) {
        moveBetween(&src, &des, s, d, afficher);
    } else if (i % 3 == 2) {
        moveBetween(&src, &aux, s, a, afficher);
    } else {
        moveBetween(&aux, &des, a, d, afficher);
    }

    if (afficher && showBoard) {
        if (!swapped) displayTowers(&src, &aux, &des);
        else          displayTowers(&src, &des, &aux);
    }
}
}

int main() {
int n, showBoard;
clock_t start, end;
double time_taken;

do {
    printf("Enter the number of disks : ");
    scanf("%d", &n);
} while (n <= 0 || n > 50);

do {
    printf("Show visual display? (1 = Yes, 0 = No): ");
    scanf("%d", &showBoard);
} while (showBoard != 0 && showBoard != 1);

printf("\nIterative solution for %d disks:\n", n);
hanoiIterative(n, 1, showBoard);

// Task 4
printf("\nExecution time (1,000,000 runs each):\n");
for (int i = 3; i <= 11; i++) {
    start = clock();

    for (int j = 0; j < 1000000; j++) {
        hanoiIterative(i, 0, 0);
    }
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    if (time_taken > 600) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        return 0;
    }
    printf("Number of disks = %d | Execution time = %.6f seconds\n", i, time_taken);
}

return 0;
}
