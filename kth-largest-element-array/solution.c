/*
Given an integer array nums and an integer k, return the kth largest element in the array.
Note that it is the kth largest element in the sorted order, not the kth distinct element.
Can you solve it without sorting?

Example 1
Input: 
    nums = [3,2,1,5,6,4],
    k = 2
Output: 5

Example 2
Input: 
    nums = [3,2,3,1,2,4,5,5,6],
    k = 4
Output: 4
*/

#include <stdlib.h>

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int findKthLargest(int* nums, int numsSize, int k) {
    int target = numsSize - k;
    int left = 0, right = numsSize - 1;

    while (left <= right) {
        int pivot = nums[left + rand() % (right - left + 1)];
        int lt = left;
        int i = left;
        int gt = right;

        while (i <= gt) {
            if (nums[i] < pivot) {
                swap(&nums[lt++], &nums[i++]);
            } else if (nums[i] > pivot) {
                swap(&nums[i], &nums[gt--]);
            } else {
                i++;
            }
        }

        if (target < lt) {
            right = lt - 1;
        } else if (target > gt) {
            left = gt + 1;
        } else {
            return pivot;
        }
    }
    
    return -1;
}