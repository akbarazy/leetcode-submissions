#include <stdbool.h>

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int* nums, int left, int right) {
    int randomIndex = left + rand() % (right - left + 1);
    swap(&nums[randomIndex], &nums[right]);
    int pivot = nums[right];
    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (nums[j] == pivot) {
            return -1;
        } else if (nums[j] < pivot) {
            i++;
            swap(&nums[i], &nums[j]);
        }
    }

    swap(&nums[i + 1], &nums[right]);
    return i + 1;
}

bool quickSort(int* nums, int left, int right) {
    if (left < right) {
        int pivot = partition(nums, left, right);

        if (pivot == -1) {
            return true;
        }

        bool leftSubarray = quickSort(nums, left, pivot - 1);
        return leftSubarray == true ? true : quickSort(nums, pivot + 1, right);
    }

    return false;
}

bool containsDuplicate(int* nums, int numsSize) {
    if (numsSize <= 1) {
        return false;
    }
    
    return quickSort(nums, 0, numsSize - 1);
}