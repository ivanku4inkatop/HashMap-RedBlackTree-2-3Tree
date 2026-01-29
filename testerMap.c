#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "hashMap.c" 

void testInsert(Map *hashMap, int size, int *insertedValues, double *time_us){
    clock_t start = clock();
    for (int i = 0; i < size; i++) {
        int num = rand() % (size * 10);
        insert(hashMap, num);
        insertedValues[i] = num; 
    }
    clock_t end = clock();
    *time_us = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Insertion: %.8f seconds\n",  *time_us);
}

void testSearch(Map *hashMap, int *values, int count, double *time_us){
    clock_t start = clock();
    int found = 0;
    for (int i = 0; i < count; i++) {
        search(hashMap, values[i]);
    }
    clock_t end = clock();
    *time_us = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Search: %.8f seconds\n", *time_us);
}

void testDeletion(Map *hashMap, int *values, int count, double *time_us){
    clock_t start = clock();
    int deleted = 0;
    for (int i = 0; i < count; i++) {
        if (search(hashMap, values[i]) != -1) {
            delete(hashMap, values[i]);
        }
    }
    clock_t end = clock();
    *time_us = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Deletion: %.8f seconds\n", *time_us);
}

void freeMap(Map *hashMap){
    free(hashMap->map);
    free(hashMap);
}

void testerQuadratic(int size) {
    Map *hashMap = malloc(sizeof(Map));
    initializeMap(hashMap, 0);

    int *insertedValues = malloc(sizeof(int) * size);
    int *deletedValues = malloc(sizeof(int) * size);

    double insertTime, searchTime, deleteTime;
    int found, deleted;

    testInsert(hashMap, size, insertedValues, &insertTime);
    testSearch(hashMap, insertedValues, size, &searchTime);
    for (int i = 0; i < size; i++) {
        deletedValues[i] = insertedValues[rand() % size];
    }
    testDeletion(hashMap, deletedValues, size, &deleteTime);

    free(insertedValues);
    free(deletedValues);
    freeMap(hashMap);
}

void testerDouble(int size) {
    Map *hashMap = malloc(sizeof(Map));
    initializeMap(hashMap, 1); 

    int *insertedValues = malloc(sizeof(int) * size);
    int *deletedValues = malloc(sizeof(int) * size);
    
    double insertTime, searchTime, deleteTime;

    testInsert(hashMap, size, insertedValues, &insertTime);
    testSearch(hashMap, insertedValues, size, &searchTime);

    for (int i = 0; i < size; i++) {
        deletedValues[i] = insertedValues[rand() % size];
    }

    testDeletion(hashMap, deletedValues, size, &deleteTime);

    free(insertedValues);
    free(deletedValues);
    freeMap(hashMap);
}

void tester(int size) {
    srand(time(NULL)); 
    printf("Testing Quadratic Probing (%d):\n", size);
    testerQuadratic(size);
    printf("\nTesting Double Hashing (%d):\n", size);
    testerDouble(size);
}

int main(void) {
    tester(50000000);
    return 0;
}