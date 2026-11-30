#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "algorithmtoolkit.h"

int main(){

    int choice;
    int n = 0;
    srand((unsigned int)time(NULL));

    printf("Enter your choice:\n");
    printf("1. Complexity Analysis\n");
    printf("2. Single Array Execution\n");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    switch (choice)
    {
    case 1:
        printf("Choose algorithm for complexity analysis:\n");
        printf("1. Bubble Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Merge Sort\n");
        printf("5. Quick Sort\n");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }
        switch (choice)
        { case 1:
                complexityCalculator(bubbleSort);
                break;
            case 2:
                complexityCalculator(selectionSort);
                break;
            case 3:
                complexityCalculator(insertionSort);
                break;
            case 4:
                complexityCalculator(mergeSort);
                break;
            case 5:
                complexityCalculator(quickSort);
                break;
            default:
                printf("Invalid choice! Exiting the program.\n");
                return 1;
        }
        break;
    case 2:{
        printf("Choose array execution: ");
        printf("1. Random Array\n");
        printf("2. Manually Enter Array\n");
        printf("3. Sorted Array\n");
        printf("4. Reverse Sorted Array\n");
        printf("5. Nearly Sorted Array\n");
        printf("6. Exit\n");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }
        printf("Enter the number of elements: ");
        if (scanf("%d", &n) != 1) {
            printf("Invalid input!\n");
            return 1;
        }
        if (n <= 0 || n > 102400) {
            printf("Invalid array size! Enter a value from 1 to 102400.\n");
            return 1;
        }
        int arr[n];
        switch (choice)
        {
            case 1: generateRandomArray(n, arr);
                break;
            case 2: takeInputArray(n, arr);
                break;
            case 3: generateSortedArray(n, arr);
                break;
            case 4: generateReverseSortedArray(n, arr);
                break;
            case 5: generateNearlySortedArray(n, arr);
                break;
            case 6: exit(0);

            default:
                printf("Invalid choice\n");
                return 1;
        }

        printf("1. Display Array\n");
        printf("2. Bubble Sort\n");
        printf("3. Selection Sort\n");
        printf("4. Insertion Sort\n");
        printf("5. Merge Sort\n");
        printf("6. Quick Sort\n");
        printf("7. linear Search\n");
        printf("8. Binary Search\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }
        switch (choice) 
        
        {
            case 1: printArray(n, arr);
                break;
            case 2:
                clockStart();
                bubbleSort(n, arr);
                clockEnd();
                printf("Array after Bubble Sort:\n");
                printArray(n, arr);
                break;
            case 3:
                clockStart();
                selectionSort(n, arr);
                clockEnd();
                printf("Array after Selection Sort:\n");
                printArray(n, arr);
                break;
            case 4:
                clockStart();
                insertionSort(n, arr);
                clockEnd();
                printf("Array after Insertion Sort:\n");
                printArray(n, arr);
                break;
            case 5:
                clockStart();
                mergeSort(n, arr);
                clockEnd();
                printf("Array after Merge Sort:\n");
                printArray(n, arr);
                break;
            case 6:
                clockStart();
                quickSort(n, arr);
                clockEnd();
                printf("Array after Quick Sort:\n");
                printArray(n, arr);
                break;
            case 7: {
                    int key;
                    printf("Enter the key to search: ");
                    if (scanf("%d", &key) != 1) {
                        printf("Invalid input!\n");
                        return 1;
                    }
                    linearSearch(n, arr, key);
                    break;
                }
            case 8: {
                    int key;
                    printf("Enter the key to search: ");
                    if (scanf("%d", &key) != 1) {
                        printf("Invalid input!\n");
                        return 1;
                    }
                    binarySearch(n, arr, key);
                    break;
                }
            case 9: exit(0);

            default: printf("Invalid choice\n");
        }
        break;
        }

    default:
        printf("Invalid choice\n");
    }


    return 0;
}