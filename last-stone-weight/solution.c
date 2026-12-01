#include <stdbool.h>

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void enqueue(int* maxHeap, int* size, int value) {
    int current = (*size)++;
    maxHeap[current] = value;

    while (current > 0) {
        int parent = (current - 1) / 2;

        if (maxHeap[current] > maxHeap[parent]) {
            swap(&maxHeap[current], &maxHeap[parent]);
            current = parent;
        } else {
            break;
        }
    }
}

int dequeue(int* maxHeap, int* size) {
    int root = maxHeap[0];
    int current = 0;
    int left = 2 * current + 1;
    int right = 2 * current + 2;
    int lastIndex = *size - 1;
    maxHeap[current] = maxHeap[lastIndex];
    maxHeap[lastIndex] = 0;
    (*size)--;
    lastIndex--;

    while (true) {
        int largest;
        
        if (left > lastIndex && right > lastIndex) {
            break;
        } else if (right > lastIndex) {
            largest = left;
        } else if (left > lastIndex) {
            largest = right;
        } else {
            largest = maxHeap[left] > maxHeap[right] ? left : right;;
        }

        if (maxHeap[largest] <= maxHeap[current]) {
            break;
        }

        swap(&maxHeap[current], &maxHeap[largest]);
        current = largest;
        left = 2 * current + 1;
        right = 2 * current + 2;
    }

    return root;
}

int lastStoneWeight(int* stones, int stonesSize) {
    if (stonesSize == 1) {
        return stones[0];
    }
    
    int maxHeap[stonesSize];
    int size = 0;

    for (int i = 0; i < stonesSize; i++) {
        enqueue(maxHeap, &size, stones[i]);
    }

    while (size > 1) {
        int firstLargest = dequeue(maxHeap, &size);
        int secondLargest = dequeue(maxHeap, &size);
        enqueue(maxHeap, &size, firstLargest - secondLargest);
    }

    return maxHeap[0];
}