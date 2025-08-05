#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to print array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// ==================== QUICK SORT ====================

// Function to partition array for quick sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Quick Sort function
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ==================== HEAP SORT ====================

// Function to heapify a subtree rooted at index i
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && arr[left] > arr[largest])
        largest = left;
    
    if (right < n && arr[right] > arr[largest])
        largest = right;
    
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

// Heap Sort function
void heapSort(int arr[], int n) {
    // Build heap (rearrange array)
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    
    // One by one extract an element from heap
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

// ==================== MERGE SORT ====================

// Function to merge two subarrays
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Create temporary arrays
    int L[n1], R[n2];
    
    // Copy data to temporary arrays
    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    // Merge the temporary arrays back into arr[left..right]
    i = 0;
    j = 0;
    k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    // Copy the remaining elements of L[], if any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    // Copy the remaining elements of R[], if any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Merge Sort function
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// ==================== UTILITY FUNCTIONS ====================

// Function to copy array
void copyArray(int source[], int destination[], int size) {
    for (int i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}

// Function to input array
void inputArray(int arr[], int* size) {
    printf("Enter the number of elements (max %d): ", MAX_SIZE);
    scanf("%d", size);
    
    if (*size > MAX_SIZE) {
        printf("Size too large! Using maximum size %d\n", MAX_SIZE);
        *size = MAX_SIZE;
    }
    
    printf("Enter %d elements:\n", *size);
    for (int i = 0; i < *size; i++) {
        scanf("%d", &arr[i]);
    }
}

// Function to generate random array
void generateRandomArray(int arr[], int* size) {
    printf("Enter the number of elements (max %d): ", MAX_SIZE);
    scanf("%d", size);
    
    if (*size > MAX_SIZE) {
        printf("Size too large! Using maximum size %d\n", MAX_SIZE);
        *size = MAX_SIZE;
    }
    
    for (int i = 0; i < *size; i++) {
        arr[i] = rand() % 100; // Random numbers 0-99
    }
    
    printf("Generated array: ");
    printArray(arr, *size);
}

int main() {
    int arr[MAX_SIZE], temp[MAX_SIZE];
    int size = 0;
    int choice;
    
    printf("=== Sorting Algorithms Implementation ===\n");
    printf("1. Quick Sort\n");
    printf("2. Heap Sort\n");
    printf("3. Merge Sort\n");
    printf("4. Compare all algorithms\n");
    printf("5. Exit\n");
    
    do {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("\n=== Quick Sort ===\n");
                printf("1. Input array manually\n");
                printf("2. Generate random array\n");
                printf("Enter choice: ");
                int subChoice;
                scanf("%d", &subChoice);
                
                if (subChoice == 1) {
                    inputArray(arr, &size);
                } else {
                    generateRandomArray(arr, &size);
                }
                
                printf("Original array: ");
                printArray(arr, size);
                
                quickSort(arr, 0, size - 1);
                
                printf("Sorted array (Quick Sort): ");
                printArray(arr, size);
                break;
                
            case 2:
                printf("\n=== Heap Sort ===\n");
                printf("1. Input array manually\n");
                printf("2. Generate random array\n");
                printf("Enter choice: ");
                scanf("%d", &subChoice);
                
                if (subChoice == 1) {
                    inputArray(arr, &size);
                } else {
                    generateRandomArray(arr, &size);
                }
                
                printf("Original array: ");
                printArray(arr, size);
                
                heapSort(arr, size);
                
                printf("Sorted array (Heap Sort): ");
                printArray(arr, size);
                break;
                
            case 3:
                printf("\n=== Merge Sort ===\n");
                printf("1. Input array manually\n");
                printf("2. Generate random array\n");
                printf("Enter choice: ");
                scanf("%d", &subChoice);
                
                if (subChoice == 1) {
                    inputArray(arr, &size);
                } else {
                    generateRandomArray(arr, &size);
                }
                
                printf("Original array: ");
                printArray(arr, size);
                
                mergeSort(arr, 0, size - 1);
                
                printf("Sorted array (Merge Sort): ");
                printArray(arr, size);
                break;
                
            case 4:
                printf("\n=== Compare All Algorithms ===\n");
                printf("1. Input array manually\n");
                printf("2. Generate random array\n");
                printf("Enter choice: ");
                scanf("%d", &subChoice);
                
                if (subChoice == 1) {
                    inputArray(arr, &size);
                } else {
                    generateRandomArray(arr, &size);
                }
                
                printf("Original array: ");
                printArray(arr, size);
                
                // Quick Sort
                copyArray(arr, temp, size);
                quickSort(temp, 0, size - 1);
                printf("Quick Sort result: ");
                printArray(temp, size);
                
                // Heap Sort
                copyArray(arr, temp, size);
                heapSort(temp, size);
                printf("Heap Sort result: ");
                printArray(temp, size);
                
                // Merge Sort
                copyArray(arr, temp, size);
                mergeSort(temp, 0, size - 1);
                printf("Merge Sort result: ");
                printArray(temp, size);
                break;
                
            case 5:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
    
    return 0;
} 