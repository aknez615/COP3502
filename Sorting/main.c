/* COP3502C PA4
This program is written by: Alyssa Knez*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXSIZE 30
#define NUMSCORES 4

#define POWER 0
#define SPEED 1
#define STAMINA 2
#define TOTAL 3

#define BASECASESIZE 30

//given function
typedef struct Monster {
    char *name;
    char element[MAXSIZE + 1];
    int scores[NUMSCORES];
} Monster;

//function prototypes
int compareTo(Monster *m1, Monster *m2, int key);
void insertionSort(Monster **list, int low, int high, int key);
void merge(Monster **list, int low, int mid, int high, int key);
void mergeSortRec(Monster **list, int low, int high, int key);
void mergeSort(Monster **list, int n, int key);
void quickSort(Monster **list, int n, int key);
void quickSortRec(Monster **list, int low, int high, int key);
void swap(Monster **a, Monster **b);
int partition(Monster **list, int low, int high, int key);

//compares two monsters using selected score
//higher score comes first, if equal then it is alphabetical
int compareTo(Monster *m1, Monster *m2, int key) {
    if (m1->scores[key] == m2->scores[key]) {
        int nameComparison = strcmp(m1->name, m2->name);

        if (nameComparison < 0) {
            return -1;
        }

        else if (nameComparison > 0) {
            return 1;
        }

        else if (nameComparison == 0) {
            return 0;
        }
    }

    else if (m1->scores[key] > m2->scores[key]) {
        return -1;
    }

    else if (m1->scores[key] < m2->scores[key]) {
        return 1;
    }

    return 0;
}

//uses insertion sort to sort specific section of monster list
void insertionSort(Monster **list, int low, int high, int key) {
    for (int i = low + 1; i <= high; i++) {
        Monster* temp = list[i];    //stores the monster being inserted
        int j = i -1;               //checks the previously sorted monsters

        //shifts monsters forward until correct position for temp is found
        while (j >= low && compareTo(list[j], temp, key) > 0) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = temp;
    }
}

//merges the sorted halves of the monster list
//uses temp pointer array to combine the halves
void merge(Monster **list, int low, int mid, int high, int key) {
    int size = high - low + 1;
    Monster **temp = malloc(size * sizeof(Monster *));

    int i = low;        //tracks left half
    int j = mid + 1;    //tracks right half
    int k = 0;          //tracks temp array

    while (i <= mid && j <= high) {
        if (compareTo(list[i], list[j], key) <= 0) {    //compares the monsters and copy the one that belongs first into temp
            temp[k] = list[i];
            i++;
            k++;
        }
        else {
            temp[k] = list[j];
            j++;
            k++;
        }
    }

    //copying left over monsters
    while (i <= mid) {
        temp[k] = list[i];
        i++;
        k++;
    }

    while(j <= high) {
        temp[k] = list[j];
        j++;
        k++;
    }

    //copies merged monsters back into original position in list
    for (int i = 0; i < size; i++) {
        list[low + i] = temp[i];
    }

    free(temp);
}

//recursively divides the monster list into smaller sections
//when section contains 30 or fewer monster, insertion sort is used
//after sorting both halves, merge combines them
void mergeSortRec(Monster **list, int low, int high, int key) {
    if (high - low + 1 <=BASECASESIZE) {
        insertionSort(list, low, high, key);
        return;
    }

    //midpoint
    int mid = (low + high) / 2;

    //recursive calls before merge so that we can merge together
    mergeSortRec(list, low, mid, key);
    mergeSortRec(list, mid + 1, high, key);

    merge(list, low, mid, high, key);
}

//wrapper function that starts merge sort
void mergeSort(Monster **list, int n, int key) {
    mergeSortRec(list, 0, n - 1, key);
}

//swapping the pointers not the structure
//allows list to be rearranged without moving the actual monsters
void swap(Monster **a, Monster **b) {
    Monster* temp = *a;
    *a = *b;
    *b = temp;
}

//partition the monster list around a randomly selected pivot
//monsters that belong before pivot are moved to the left, belong after
//moved to the right and returns pivots final position
int partition(Monster **list, int low, int high, int key) {
    //randomly selects a pivot
    int i = low + rand() % (high - low + 1);

    //moves the selected pivot to the beginning
    swap(&list[low], &list[i]);
    int lowpos = low;
    low++;

    while (low <= high) {
        while (low <= high && compareTo(list[low], list[lowpos], key) <= 0) {
            low++;
        }

        while (high >= low && compareTo(list[high], list[lowpos], key) > 0) {
            high--;
        }

        if (low < high) {
            swap(&list[low], &list[high]);
        }
    }

    //places pivot in its final sorted position
    swap(&list[lowpos], &list[high]);
    return high;
}

//wrapped function that starts quick sort
void quickSort(Monster **list, int n, int key) {
    quickSortRec(list, 0, n - 1, key);
}

//recursively sorts the monster list using quick sort
//uses insertion sort for arrays containing 30 or fewer monsters
//paritions list and recursively sorts both sides if not
void quickSortRec(Monster **list, int low, int high, int key) {
    if (low >= high) {
        return;
    }

    if (high - low + 1 <= BASECASESIZE) {
        insertionSort(list, low, high, key);
        return;
    }

    int split = partition(list, low, high, key);

    quickSortRec(list, low, split - 1, key);
    quickSortRec(list, split + 1, high, key);
}

int main(void) {
    //reads number of monsters and allocates the two pointers
    int N = 0;
    scanf("%d", &N);
    Monster **overallList = malloc(N * sizeof(Monster*));
    Monster **speedList = malloc(N * sizeof(Monster*));

    //seds the random number generator for quick sort pivot selection
    srand(time(NULL));

    //reads each monster's information and dynamically allocates its memory
    for (int i = 0; i < N; i++) {
        overallList[i] = malloc(sizeof(Monster));

        char tempName[MAXSIZE + 1];
        scanf("%30s", tempName);

        //getting # of char plus 1 and allocating memory to store the name
        int nameLength = strlen(tempName) + 1;
        overallList[i]->name = malloc(nameLength * sizeof(char));
        strcpy(overallList[i]->name, tempName);

        scanf("%30s", overallList[i]->element);
        scanf("%d %d %d", &overallList[i]->scores[POWER], &overallList[i]->scores[SPEED], &overallList[i]->scores[STAMINA]);
        overallList[i]->scores[TOTAL] = overallList[i]->scores[POWER] + overallList[i]->scores[SPEED] + overallList[i]->scores[STAMINA];

        //copies the pointer
        speedList[i] = overallList[i];
    }

    mergeSort(overallList, N, TOTAL);
    quickSort(speedList, N, SPEED);

    printf("Overall Expedition Ranking\n");
    for (int i = 0; i < N; i++) {
        printf("%d. %-15s %d\n", i + 1, overallList[i]->name, overallList[i]->scores[TOTAL]);
    }

    printf("\nSpeed Challenge Ranking\n");
    for (int i = 0; i < N; i++) {
        printf("%d. %-15s %d\n", i + 1, speedList[i]->name, speedList[i]->scores[SPEED]);
    }

    //frees allocated memory
    for (int i = 0; i < N; i++) {
        free(overallList[i]->name);
        free(overallList[i]);
    }

    free(overallList);
    free(speedList);

    return 0;
}