#include <stdio.h>
#include "sorting_algorithms.c"

void test_sorting_algorithms() {
    int arr1[] = {5, 2, 9, 1, 5, 6};
    int arr2[] = {5, 2, 9, 1, 5, 6};
    int arr3[] = {5, 2, 9, 1, 5, 6};
    int n = 6;

    printf("Original array: ");
    printArray(arr1, n);

    printf("Test: Quick Sort\n");
    quickSort(arr1, 0, n - 1);
    printArray(arr1, n);

    printf("Test: Heap Sort\n");
    heapSort(arr2, n);
    printArray(arr2, n);

    printf("Test: Merge Sort\n");
    mergeSort(arr3, 0, n - 1);
    printArray(arr3, n);
}

int main() {
    test_sorting_algorithms();
    return 0;
} 