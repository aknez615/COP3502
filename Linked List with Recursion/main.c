#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node* insert(struct node* list, int d) {
    if (list == NULL) { //base case
        struct node *newNode = malloc(sizeof(struct node));

        newNode->data = d;
        newNode->next = NULL;

        return newNode;
    }

    else if (d < list->data) { //inserting before a number
        struct node *newNode = malloc(sizeof(struct node));

        newNode->data = d;
        newNode->next = list; //wanting to point to the node that list currently points to

        return newNode;
    }

    else if (d == list->data) {
        return list;
    }

    else {
        list->next = insert(list->next, d);
        return list;
    }
}

struct node* del(struct node* list, int d) {
    if (list == NULL) {
        return list;
    }

    else if (d == list->data) {
        struct node *temp = list->next; //storing list->next before freeing

        free(list); //freeing the del node

        return temp;
    }

    else if (d < list->data) {
        return list;
    }

    list->next = del(list->next, d);

    return list;
}

void print(struct node *list) {
    if (list == NULL) {
        return;
    }

    printf("->%d", list->data);
    print(list->next);
}

void freeList(struct node* list) {
    if (list == NULL) {
        return;
    }

    freeList(list->next);
    free(list);
}

void copy(struct node *q, struct node **s) {
    if (q == NULL) {
        *s = NULL;
        return;
    }

    *s = malloc(sizeof(struct node));
    (*s)->data = q->data;

    copy(q->next, &((*s)->next));
}

//forgot to add main for my first submission
int main( ) {
    int number = 0, choice=0;
    struct node *pList=NULL;
    struct node *nList = NULL;
    // Let the user add values until they enter -1.
    while(choice!= 4)
    {
        // Get the operation.
        printf("\nDo you want to (1)insert, (2)delete, (3)Copy (4)quit.\n");
        scanf("%d", &choice);
        printf("Your choice is %d\n", choice);
        // Execute the operation.
        if (choice == 1)
        {
            // Get the number.
            printf("Enter the value to insert\n");
            scanf("%d", &number);
            pList = insert(pList, number);
            // Look at the list.
            printf("Items in linked list: ");
            print(pList);
            //printf("\n");
        }
        else if (choice == 2)
        { // Get the number.
            printf("Enter the value to delete.\n");
            scanf("%d", &number);
            pList = del(pList, number);
            // Look at the list.
            printf("Items in linked list: ");
            print(pList);
            //printf("\n");
        }
        else if (choice == 3)
        {
            if (nList)
            freeList(nList);
            copy(pList, &nList); //passing reference of nList as it is not returning anything
            // Look at the list.
            printf("Items in NEW linked list: ");
            print(nList);
            // printf("\n");
        }
        else
        {
            break;
        }
    }
    freeList(nList);
    freeList(pList);
    printf("\nBye..\n");
    return 0;
}