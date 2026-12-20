#include <stdio.h>
#include <stdlib.h>

// first we define the structure for a patient 
//نعرف المرضى
typedef struct Patient {
    int id;
    char name[30];
    int priority;
} Patient; 

// then we define the structure for a node in the linked list and a queue of patients
typedef struct Node {
    Patient data;
    struct Node* next;
} Node; 

 typedef struct Queue {
    Node *front;
    Node *rear;
} Queue;

// fonction Initialize Queue 
void init_queue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

// function to check if the queue is empty
int is_empty(Queue *q) {
    return (q->front == NULL);
}

// function to add a patient to the queue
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

// function to remove a patient from the queue
Patient dequeue(Queue *q, Patient* p) {
    if(is_empty(q)) {
        printf("The queue is empty!\n");
        return 0;
    }

    Node *temp = q->front;
    *p = temp->data;

    q->front = q->front->next;

    if (q->front == NULL){
     q->rear = NULL;
    }
    free(temp);
    return p;
}
//AddPatient 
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
//reatPatient معالجة المريض
void treatpatient(Queue Q[]){
    Patient p;
    if (!is_empty(&Q[0])) {
        p = dequeue(&Q[0]);
      
        
    } else if (!is_empty(&Q[1])) {
        p = dequeue(&Q[1]);
      
        
    } else if (!is_empty(&Q[2])) {
        p = dequeue(&Q[2]);
      
        
    } else {
        printf("No patients to treat\n");
        return;
    }
    printf("patient treated: ID=%d, Name=%s, Priority=%d\n", p.id, p.name, p.priority);
}

// function to display the patients in the queue
void DisplayQueue(Queue* q) {
    Node* curr = q->front;

    while (curr != NULL) {
        printf("%s -> ", curr->data.name);
        curr = curr->next;
    }

    printf("NULL\n");
}

void DisplayAll(Queue Q[]) {

    printf("\nPriority 1: ");
    DisplayQueue(&Q[0]);

    printf("Priority 2: ");
    DisplayQueue(&Q[1]);

    printf("Priority 3: ");
    DisplayQueue(&Q[2]);
}

//main function
int main() {
    Queue Q[3];
    for (int i = 0; i < 3; i++) {
        init_queue(&Q[i]);
    }
    int choice;
    Patient p;
    do {
        printf("\n1. Add patient\n");
        printf("2. Treat patient\n");
        printf("3. Display all patients\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter patient ID: ");
                scanf("%d", &p.id);
                printf("Enter patient name: ");
                scanf("%s", p.name);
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
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 4);
    return 0;
}
