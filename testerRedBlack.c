#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "implementation_RedBlack.c"

void testInsert(Node **root, int size, double *time) {
    clock_t start = clock();
    for (int i = 0; i < size; i++) {
        int num = rand() % (size * 10);
        insert(root, num);
    }
    clock_t end = clock();
    *time = (double)(end - start) / CLOCKS_PER_SEC;
}

void testSearch(Node *root, int *values, int count, double *time) {
    clock_t start = clock();
    int found = 0;
    for (int i = 0; i < count; i++) {
        search(root, values[i]) != NULL;
    }
    clock_t end = clock();
    *time = (double)(end - start) / CLOCKS_PER_SEC;
}

void testDeletion(Node **root, int *values, int count, double *time) {
    clock_t start = clock();
    int deleted = 0;
    for (int i = 0; i < count; i++) {
        if (search(*root, values[i]) != NULL) {  
            delete(root, values[i]);
        }
    }
    clock_t end = clock();
    *time= (double)(end - start) / CLOCKS_PER_SEC;
}

void tester(int size){
    Node* root = NULL;
    srand(time(NULL));

    int *insertedValues = malloc(sizeof(int) * size);
    int *deletedValues = malloc(sizeof(int) * size);

    double insert_time, search_time, delete_time;

    testInsert(&root, size, &insert_time);
    printf("Insertion: %.6f seconds\n", insert_time);

    for (int i = 0; i < size; i++) {
        insertedValues[i] = rand() % (size * 10);
    }

    for (int i = 0; i < size; i++) {
        insertedValues[i] = rand() % size;
    }

    testSearch(root, insertedValues, size, &search_time);
    printf("Search: %.6f seconds\n",search_time);

    for (int i = 0; i < size; i++) {
        deletedValues[i] = insertedValues[rand() % size];
    }

    testDeletion(&root, deletedValues, size, &delete_time);
    printf("Deletion: %.6f seconds\n",delete_time);

    free(insertedValues);
    free(deletedValues);

}

int main(void) {
    tester(50000000);
    return 0;
}
