/*COP 3502C PA3
This program is written by: Alyssa Knez*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Monster {
    char name[51];
    char element[31];
    int level;
    int hp;
} Monster;

typedef struct Node {
    Monster* monster;
    struct Node* next;
} Node;

typedef struct Queue {
    Node* front;
    Node* back;
    int size;
} Queue;

typedef struct WillsPC {
    Queue* storageBox;
    Node* activeRosterHead;
} WillsPC;

Queue* createQueue(void) {
    Queue* q = malloc(sizeof(Queue));
    q->front = NULL;
    q->back = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue* q, Monster* m) { //adds monster to the back of the storage queue
    Node* newNode = malloc(sizeof(Node));
    newNode->monster = m;
    newNode->next = NULL;

    if (q->size == 0) { //if there are no monsters then queue is empty
        q->front = newNode;
        q->back = newNode;
    }
    else {
        q->back->next = newNode;
        q->back = newNode;
    }

    q->size += 1; //increment size as we keep adding nodes
}

Monster* dequeue(Queue* q) {
    if (q->size == 0) {
        //no monster to return
        return NULL;
    }

    Monster* tempM = q->front->monster; //q->front is the first node and monster accesses monster pointer
    Node* tempN = q->front; //q->front is the first node so we can save and free later

    q->front = q->front->next; //updates q->front to next node after removing previous node
    
    if (q->front == NULL) {
        q->back = NULL; //front is NULL so back needs to match
    }

    free(tempN);
    q->size -= 1; //decreasing size after temp node is freed

    return tempM;
}

Node* insertRosterSorted(Node* head, Monster* m) {
    Node* newNode = malloc(sizeof(Node));
    newNode->monster = m;
    newNode->next = NULL;

    Node* current = head;

    //if the head is empty
    if (head == NULL) {
        newNode->next = head;
        return newNode;
    }

    //if level is greater OR if level is equal and HP is greater then monster goes before
    else if (m->level > current->monster->level || (m->level == current->monster->level && m->hp > current->monster->hp)) {
        newNode->next = head;
        return newNode;
    }

    //finding the node before the insertion
    while (current->next != NULL && (current->next->monster->level > m->level || (current->next->monster->level == m->level && current->next->monster->hp >= m->hp))) {
        current = current->next;
    }

    newNode->next = current->next; //saving the rest of the list before adding new monster
    current->next = newNode; //newNode points to next monster while current points to previous

    return head;
}

Node* depositBackToPC(Node* head, Queue* q, const char* monsterName) {
    Node* current = head;
    Node* previous = NULL;
    
    while (current != NULL && strcmp(current->monster->name, monsterName) != 0) { //comparing the two monster names
        previous = current; //setting previous to the current node
        current = current->next; //when setting current next so we keep the values
    }

    if (current == NULL) {
        printf("[ERROR] %s is not in the Active Roster.\n", monsterName);
        return head;
    }

    Monster* savedMonster = current->monster; //save monster pointer before we free the node

    if (current == head) {
        head = current->next; //setting monster head to the next node
    }

    else {
        previous->next = current->next; //removes chosen monster and connects previous monster to next monster
    }

    free(current); //frees old node but don't free savedMonster or else it will point to nothing
    enqueue(q, savedMonster);

    printf("[EVENT] Returned %s from Active Roster back to Will's PC.\n", monsterName);

    return head;
}

Node* releaseFainted(Node* head, int minHp, int* releasedCount) {
    Node* current = head;
    Node* previous = NULL;
    *releasedCount = 0;
    
    while (current != NULL) {
        Node* temp = current->next; //saving the next node before we free anything

        if (current->monster->hp < minHp) {
            if (current == head) {
                head = temp;
            }

            else {
                previous->next = temp;
            }

            free(current->monster);
            free(current);

            *releasedCount += 1;

            current = temp;
        }

        else {
            previous = current;
            current = temp;
        }
    }

    return head;
}

void displayStorage(WillsPC* pc) {
    int first = 1; //BOOL, changes to 0 once the first monster gets printed, it is used for printing the arrows (->)
    
    int count = 0; //count for traversing active roster to count its node
    Node* currentR = pc->activeRosterHead;
    
    Node* currentS = pc->storageBox->front;

    printf("--- WILL'S PC STATUS ---\n");

    if (pc->storageBox->size == 0) { //no monsters in storage
        printf("Storage Box Queue (0): EMPTY\n");
    }

    else {
        printf("Storage Box Queue (%d): ", pc->storageBox->size);
        
        while (currentS != NULL) {
            if (first == 1)
            {
                printf("%s [Lv: %d]", currentS->monster->name, currentS->monster->level);
                first = 0;
            }

            else {
                printf(" -> ");
                printf("%s [Lv: %d]", currentS->monster->name, currentS->monster->level);
            }

            currentS = currentS->next;
        }
        printf("\n");
    }

    first = 1;
    
    if (pc->activeRosterHead == NULL) { //there isn't an active roster
        printf("Active Roster (0): EMPTY\n");
    }

    else {
        while (currentR != NULL) {
            count += 1; //counts the node we are currently at before moving forward
            currentR = currentR->next;
        }

        currentR = pc->activeRosterHead;
        printf("Active Roster (%d): ", count);

        while (currentR != NULL) {
            if (first == 1) {
                printf("%s [Lv: %d]", currentR->monster->name, currentR->monster->level);
                first = 0;
            }

            else {
                printf(" -> ");
                printf("%s [Lv: %d]", currentR->monster->name, currentR->monster->level);
            }

            currentR = currentR->next;
        }
        printf("\n");
    }

    printf("------------------------\n");
}

WillsPC* createWillsPC(void) {
    WillsPC* pc = malloc(sizeof(WillsPC)); //allocates memory for pc structure
    pc->storageBox = createQueue(); //storage queue
    pc->activeRosterHead = NULL; //empty active roster

    return pc;
}

void releaseWillsPC(WillsPC* pc) {
    if (pc == NULL) { //if pc is empty, return
        return;
    }

    Node* currentR = pc->activeRosterHead;
    Node* currentS = pc->storageBox->front;

    while (currentS != NULL) {
        Node* tempS = currentS->next;

        free(currentS->monster);
        free(currentS);

        currentS = tempS;
    }

    while (currentR != NULL) {
        Node* tempR = currentR->next;

        free(currentR->monster);
        free(currentR);

        currentR = tempR;
    }

    free(pc->storageBox);
    free(pc);
}

int main(void) {
    WillsPC* pc = createWillsPC(); //manages both storage queue and active roster
    char command[50];

    while (scanf("%49s", command) == 1) {
        if (strcmp(command, "DEPOSIT_PC") == 0) {
            Monster* m = malloc(sizeof(Monster));
            //using 50 char for name and 30 char for element
            scanf("%50s %30s %d %d", m->name, m->element, &m->level, &m->hp);
            enqueue(pc->storageBox, m);
            printf("[EVENT] Deposited to Will's PC: %s (%s, Lv: %d, HP: %d)\n", m->name, m->element, m->level, m->hp);
        }

        else if (strcmp(command, "WITHDRAW_PARTY") == 0) {
            int requested; //amount of requested monsters
            int withdrawn = 0; //amount of monsters actually taken out
            //input for requested count
            scanf("%d", &requested);

            while (requested > withdrawn) {
                Monster* m = dequeue(pc->storageBox);
                if (m == NULL) {
                    break;
                }

                pc->activeRosterHead = insertRosterSorted(pc->activeRosterHead, m);
                withdrawn += 1;
            }

            printf("[EVENT] Withdrew %d monster(s) from Will's PC to Active Roster.\n", withdrawn);
        }

        else if (strcmp(command, "DEPOSIT_BACK") == 0) {
            char monsterName[51];
            scanf("%50s", monsterName);
            //the print calls are inside the deposit function
            pc->activeRosterHead = depositBackToPC(pc->activeRosterHead, pc->storageBox, monsterName);
        }

        else if (strcmp(command, "RELEASE_FAINTED") == 0) {
            int minHp;
            int counter = 0;
            scanf("%d", &minHp);

            pc->activeRosterHead = releaseFainted(pc->activeRosterHead, minHp, &counter);
            printf("[EVENT] Released %d fainted monster(s) with HP below %d.\n", counter, minHp);
        }

        else if (strcmp(command, "DISPLAY_STORAGE") == 0) {
            displayStorage(pc);
        }

        else if (strcmp(command, "LOGOFF_PC") == 0) {
            printf("[EVENT] Logged off Will's PC.\n");
            releaseWillsPC(pc);
            break;
        }
    }

    return 0;
}