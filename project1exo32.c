
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure for a patient
typedef struct Patient {
    int id;
    char name[30];
    int priority;
} Patient;

// Structure for a node
typedef struct Node {
    Patient data;
    struct Node* next;
} Node;

// Structure for a queue
typedef struct Queue {
    Node *front;
    Node *rear;
} Queue;


// Initialize Queue
void init_queue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

// Check if queue is empty
int is_empty(Queue *q) {
    return (q->front == NULL);
}

// Add a patient to the queue
void enqueue(Queue *q, Patient p) {
    Node *new_node = (Node*)malloc(sizeof(Node));

    if (new_node == NULL) {
        printf("Memory allocation error\n");
        return;
    }

    new_node->data = p;
    new_node->next = NULL;

    if (is_empty(q)) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
}

// Remove a patient from the queue
Patient dequeue(Queue *q, Patient* p) {
    if (is_empty(q)) {
        printf("The queue is empty!\n");
        Patient empty_patient = {0, "", 0};
        *p = empty_patient;
        return *p;
    }

    Node *temp = q->front;
    *p = temp->data;

    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    return *p;
}


// Add patient according to priority
void add_patient(Queue Q[], Patient p) {
    if (p.priority == 1) {
        enqueue(&Q[0], p);
    } else if (p.priority == 2) {
        enqueue(&Q[1], p);
    } else if (p.priority == 3) {
        enqueue(&Q[2], p);
    } else {
        printf("Invalid priority\n");
    }
}


// ITERATIVE FUNCTION
void treat_iterative_test(Queue Q[]) {
    Patient p;
    int i = 0;

    while (i < 3 && is_empty(&Q[i])) {
        i++;
    }

    if (i < 3) {
        dequeue(&Q[i], &p);
    }
}


// RECURSIVE FUNCTION
int find_priority(Queue Q[], int i) {

    // Base case
    if (i == 3) {
        return -1;
    }

    if (!is_empty(&Q[i])) {
        return i;
    }

    // Recursive call
    return find_priority(Q, i + 1);
}


void treatpatient_recursive(Queue Q[]) {
    Patient p;

    int i = find_priority(Q, 0);

    if (i == -1) {
        printf("No patients to treat\n");
        return;
    }

    p = dequeue(&Q[i], &p);

    printf("Patient treated: ID=%d, Name=%s, Priority=%d\n",
           p.id, p.name, p.priority);
}


// Display one queue
void DisplayQueue(Queue* q) {
    Node* curr = q->front;

    while (curr != NULL) {
        printf("%s -> ", curr->data.name);
        curr = curr->next;
    }

    printf("NULL\n");
}


// Display all queues
void DisplayAll(Queue Q[]) {
    printf("\nPriority 1: ");
    DisplayQueue(&Q[0]);

    printf("Priority 2: ");
    DisplayQueue(&Q[1]);

    printf("Priority 3: ");
    DisplayQueue(&Q[2]);
}
// Iterative treatment for execution time
void treat_iterative_test(Queue Q[]) {
    Patient p;

    if (!is_empty(&Q[0])) {
        dequeue(&Q[0], &p);
    }
    else if (!is_empty(&Q[1])) {
        dequeue(&Q[1], &p);
    }
    else if (!is_empty(&Q[2])) {
        dequeue(&Q[2], &p);
    }
}

// Recursive treatment for execution time
void treat_recursive_test(Queue Q[], int i) {
    Patient p;

    if (i == 3)
        return;

    if (!is_empty(&Q[i])) {
        dequeue(&Q[i], &p);
    }
    else {
        treat_recursive_test(Q, i + 1);
    }
}

// Function to measure execution time
void execution_time() {

    Queue Q[3];
    Patient p;

    clock_t start, end;
    double time_taken;

    int i;

    // Initialize queues
    for (i = 0; i < 3; i++) {
        init_queue(&Q[i]);
    }

    p.id = 1;
    strcpy(p.name, "Patient");
    p.priority = 3;

    // ITERATIVE EXECUTION TIME
    start = clock();

    for (i = 0; i < 1000000; i++) {
        enqueue(&Q[2], p);
        treat_iterative_test(Q);
    }

    end = clock();

    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nIterative Execution time: %f seconds\n",
           time_taken);


    // RECURSIVE EXECUTION TIME
    start = clock();

    for (i = 0; i < 1000000; i++) {
        enqueue(&Q[2], p);
        treat_recursive_test(Q, 0);
    }

    end = clock();

    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Recursive Execution time: %f seconds\n",
           time_taken);
}


// MAIN FUNCTION
int main() {

    Queue Q[3];

    for (int i = 0; i < 3; i++) {
        init_queue(&Q[i]);
    }

    int choice;
    Patient p;

    do {
        printf("1. Add patient\n");
        printf("2. Treat patient (Iterative)\n");
        printf("3. Display all patients\n");
        printf("4. Treat patient (Recursive)\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter patient ID: ");
                scanf("%d", &p.id);

                printf("Enter patient name: ");
                scanf("%29s", p.name);

                printf("Enter patient priority (1-3): ");
                scanf("%d", &p.priority);

                add_patient(Q, p);
                break;

            case 2:
                treatpatient(Q);
                break;

            case 3:
                DisplayAll(Q);
                break;

           case 4:
               treatpatient_recursive(Q);
               break;
           
            case 5:
               printf("Exiting...\n");
               break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 5);

    // Compare execution times
    execution_time();

    return 0;
}
