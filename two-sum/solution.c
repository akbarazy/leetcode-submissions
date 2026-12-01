#include <stdlib.h>

#define TABLE_SIZE 10

struct Node {
    int key;
    int value;
    struct Node* next;
};

struct HashMap {
    struct Node* buckets[TABLE_SIZE];
};

int hash(int key) {
    int hash = key % TABLE_SIZE;
    return hash < 0 ? hash + TABLE_SIZE : hash;
}

struct HashMap* createMap() {
    struct HashMap* map = (struct HashMap*) malloc(sizeof(struct HashMap));

    for (int i = 0; i < TABLE_SIZE; i++) {
        map->buckets[i] = NULL;
    }
    
    return map;
}

void insert(struct HashMap* map, int key, int value) {
    unsigned int index = hash(key);
    struct Node* currentNode = map->buckets[index];

    while (currentNode != NULL) {
        if (currentNode->key == key) {
            currentNode->value = value;
            return;
        }

        currentNode = currentNode->next;
    }
    
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    newNode->key = key;
    newNode->value = value;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

int find(struct HashMap* map, int key) {
    struct Node* currentNode = map->buckets[hash(key)];
    
    while (currentNode != NULL) {
        if (currentNode->key == key) {
            return currentNode->value;
        }

        currentNode = currentNode->next;
    }

    return -1;
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    struct HashMap* numberIndex = createMap();
    int* result = (int*) malloc(2 * sizeof(int));

    for (int i = 0; i < numsSize; i++) {
        int currentNumber = nums[i];
        int complement = target - currentNumber;
        int index = find(numberIndex, complement);
        
        if (index > -1) {
            result[0] = index;
            result[1] = i;
            *returnSize = 2;
            return result;
        }
        
        insert(numberIndex, currentNumber, i);
    }

    *returnSize = 0;
    return NULL;
}