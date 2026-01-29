#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_SIZE 5
#define LOAD_COIFICIENT 7
#define DELETED -1 

typedef struct Item {
    int key;
    int value;
} Item;

typedef struct Map {
    int size;
    int maxSize;
    int type; // 0 - quadratic, 1 - double
    Item* map;
} Map;

void initializeMap(Map* hashMap, int type);
int isPrime(int n);
int nextPrime(int n);
void resizeMap(Map *hashMap);
void insert(Map *hashMap, int data);
int search(Map *hashMap, int data);
void delete(Map *hashMap, int data);

void initializeMap(Map* hashMap, int type) {
    hashMap->size = 0;
    hashMap->maxSize = MIN_SIZE;
    hashMap->type = type;
    hashMap->map = malloc(hashMap->maxSize * sizeof(Item));
    for (int i = 0; i < hashMap->maxSize; i++) {
        hashMap->map[i].key = 0;
        hashMap->map[i].value = 0;
    }
}

int isPrime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int nextPrime(int n) {
    while (!isPrime(n++));
    return n - 1; 
}

void resizeMap(Map *hashMap) {
    int oldMaxSize = hashMap->maxSize;
    Item *oldMap = hashMap->map;

    hashMap->maxSize = nextPrime(hashMap->maxSize * 2);
    hashMap->map = malloc(hashMap->maxSize * sizeof(Item));
    for (int i = 0; i < hashMap->maxSize; i++) {
        hashMap->map[i].key = 0;
        hashMap->map[i].value = 0;
    }
    hashMap->size = 0;

    for(int i = 0; i < oldMaxSize; i++){
        if(oldMap[i].value != 0 && oldMap[i].value != DELETED){
            insert(hashMap, oldMap[i].value);
        }
    }
    free(oldMap);
}

void insert(Map *hashMap, int data) {
    if(hashMap->size >= hashMap->maxSize * LOAD_COIFICIENT / 10){
        resizeMap(hashMap);
    }

    int baseIndex = data % hashMap->maxSize;
    int key2 = 1 + (data % (hashMap->maxSize - 1));

    for(int i = 0; i < hashMap->maxSize; i++){
        int position;
        if(hashMap->type == 0){
            position = (baseIndex + i * i) % hashMap->maxSize; 
        } 
        else{
            position = (baseIndex + i * key2) % hashMap->maxSize; 
        }

        if(hashMap->map[position].value == data){
            return;
        }
        if(hashMap->map[position].value == 0 || hashMap->map[position].value == DELETED){
            hashMap->map[position].value = data;
            hashMap->map[position].key = data;
            hashMap->size++;
            return;
        }
    }
}

int search(Map *hashMap, int data) {
    int baseIndex = data % hashMap->maxSize;
    int key2 = 1 + (data % (hashMap->maxSize - 1));

    for (int i = 0; i < hashMap->maxSize; i++) {
        int position;
        if(hashMap->type == 0){
            position = (baseIndex + i * i) % hashMap->maxSize; 
        } 
        else{
            position = (baseIndex + i * key2) % hashMap->maxSize; 
        }
        if(hashMap->map[position].value == data){
            return position;
        }
        if(hashMap->map[position].value == 0){ 
            return -1;
        }
    }
    return -1;
}

void delete(Map *hashMap, int data) {
    int position = search(hashMap, data);
    if (position != -1) {
        hashMap->map[position].value = DELETED; 
        hashMap->map[position].key = DELETED;
        hashMap->size--;
    }
}
