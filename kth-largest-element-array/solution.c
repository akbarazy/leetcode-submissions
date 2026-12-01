#include <stdlib.h>

struct MaxHeap {
    int* queue;
    int capacity;
    int size;
};

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void enqueue(struct MaxHeap* maxHeap, int value) {
    if (maxHeap->size == maxHeap->capacity) {
        return;
    }

    int current = maxHeap->size;
    maxHeap->queue[current] = value;
    maxHeap->size++;

    while (current > 0) {
        int parent = (current - 1) / 2;

        if (maxHeap->queue[current] > maxHeap->queue[parent]) {
            swap(&maxHeap->queue[current], &maxHeap->queue[parent]);
        }
        
        current = parent;
    }
}

void dequeue(struct MaxHeap* maxHeap) {
    int lastIndex = maxHeap->size - 1;
    int current = 0;
    int left = (current * 2) + 1;
    int right = (current * 2) + 2;
    maxHeap->queue[0] = maxHeap->queue[lastIndex];
    maxHeap->size--;
    lastIndex--;

    while (
        (left <= lastIndex || right <= lastIndex) &&
        (maxHeap->queue[current] < maxHeap->queue[left] || 
        maxHeap->queue[current] < maxHeap->queue[right])
    ) {
        if (maxHeap->queue[left] > maxHeap->queue[right]) {
            swap(&maxHeap->queue[current], &maxHeap->queue[left]);
            current = left;
        } else {
            swap(&maxHeap->queue[current], &maxHeap->queue[right]);
            current = right;
        }

        left = (current * 2) + 1;
        right = (current * 2) + 2;
    }
}

int findKthLargest(int* nums, int numsSize, int k) {
    struct MaxHeap maxHeap;
    maxHeap.queue = (int*)malloc(numsSize * sizeof(int));
    maxHeap.capacity = numsSize;
    maxHeap.size = 0;

    for (size_t i = 0; i < numsSize; i++) {
        enqueue(&maxHeap, nums[i]);
    }

    if (k == 1) {
        return maxHeap.queue[0];
    }

    for (size_t i = 0; i < k - 1; i++) {
        dequeue(&maxHeap);
    }

    return maxHeap.queue[0];
}