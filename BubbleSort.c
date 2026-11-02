#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// utility functions
void takeInputArray(int n, int arr[]);
void printArray(int n, int arr[]);
void generateRandomArray(int n, int arr[]);
void generateSortedArray(int n, int arr[]);
void generateReverseSortedArray(int n, int arr[]);
void generateNearlySortedArray(int n, int arr[]);
void copyArray(int n, int source[], int destination[]);
void complexityCalculator(void (*algo)(int, int[]), int n, int arr[]);
void printComplexityResults(double result[11][4]);


// basic sorting algorithms
void bubbleSort(int n, int arr[]);
void selectionSort(int n, int arr[]);
void insertionSort(int n, int arr[]);

// For header file
void clockStart();
void clockEnd();
double measureTime(void (*algo)(int, int[]), int n, int arr[]);

// searching algorithms
void linearSearch(int n, int arr[], int key);

int main()
{
    int key;
    printf("Welcome to the Algorithm Analysis Toolkit!\n");
    printf("Choose weather you need manual array input (1) ; random array generation (2) or you want to test complexity analysis (3)\n");
    int inputChoice;
    scanf("%d", &inputChoice);
    if (inputChoice != 1 && inputChoice != 2 && inputChoice != 3)
    {
        printf("Invalid input choice");
        return 1;
    }
    int n;

    printf("Enter Number of elements : ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Invalid array size!\n");
        return 1;
    }

    int num[n];

    if (inputChoice == 1)
    {
        printf("You have chosen manual array input.\n");
        takeInputArray(n, num);
    }
    else if (inputChoice == 2)
    {
        printf("You have chosen random array generation.\n");
        int choice;
        printf("Choose the type of array to generate:\n");
        printf("1. Random Array\n");
        printf("2. Sorted Array\n");
        printf("3. Reverse Sorted Array\n");
        printf("4. Nearly Sorted Array\n");
        printf("5. Go to previous section\n");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            generateRandomArray(n, num);
            break;
        case 2:
            generateSortedArray(n, num);
            break;
        case 3:
            generateReverseSortedArray(n, num);
            break;
        case 4:
            generateNearlySortedArray(n, num);
            break;
        case 5:
            printf("Returning to previous section.\n");
            main();
            break;
        default:
            printf("Invalid choice! Exiting the program.\n");
            return 1;
        }
    }
    if (inputChoice == 3)
    {
        printf("You have chosen complexity analysis.\n");
        int choice;
        printf("Choose the algorithm for complexity analysis:\n");
        printf("1. Bubble Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            complexityCalculator(bubbleSort, n, num);
            break;
        case 2:
            complexityCalculator(selectionSort, n, num);
            break;
        case 3:
            complexityCalculator(insertionSort, n, num);
            break;
        default:
            printf("Invalid choice! Exiting the program.\n");
            return 1;
        }
    }
    else
    {
        printf("Invalid choice! Exiting the program.\n");
        return 1;
    }

    int choice;
    do
    {
        printf("\n--- ALGORITHM ANALYSIS TOOLKIT ---\n");
        printf("1. Display Array\n");
        printf("2. Bubble Sort\n");
        printf("3. Selection Sort\n");
        printf("4. Insertion Sort\n");
        printf("5. Linear Search\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printArray(n, num);
            break;

        case 2:
            bubbleSort(n, num);
            printf("Array after Bubble Sort:\n");
            printArray(n, num);
            printf("Time Complexity: O(n^2)\n");
            break;

        case 3:
            selectionSort(n, num);
            printf("Array after Selection Sort:\n");
            printArray(n, num);
            printf("Time Complexity: O(n^2)\n");
            break;

        case 4:
            insertionSort(n, num);
            printf("Array after Insertion Sort:\n");
            printArray(n, num);
            printf("Time Complexity: O(n^2)\n");
            break;
        case 5:
            printf("Enter the key to search: ");
            scanf("%d", &key);
            linearSearch(n, num, key);
            break;
        case 6:
            printf("Exiting the program.\n");
            break;

        default:
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}

void takeInputArray(int n, int arr[])
{

    for (int i = 0; i < n; i++)
    {
        printf("Enter %d element : ", i);
        scanf("%d", &arr[i]);
    }
}

void printArray(int n, int arr[])
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int n, int arr[])
{
    clockStart();
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            int temp;
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    clockEnd();
}

void selectionSort(int n, int arr[])
{
    clockStart();
    for (int i = 0; i < n - 1; i++)
    {
        int min = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[min] > arr[j])
            {
                min = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;
    }
    clockEnd();
}

void insertionSort(int n, int arr[])
{
    clockStart();
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j;
        for (j = i - 1; j >= 0 && arr[j] > key; j--)
        {
            arr[j + 1] = arr[j];
        }
        arr[j + 1] = key;
    }
    clockEnd();
}

void mergeSort(int n, int arr[])
{
}

clock_t startTime;

void clockStart()
{
    startTime = clock();
}

void clockEnd()
{
    clock_t endTime = clock();
    double timeTaken = (double)(endTime - startTime) / CLOCKS_PER_SEC;
    printf("Time taken: %.6f seconds\n", timeTaken);
}

void generateRandomArray(int n, int arr[])
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % 100;
    }
}

void generateSortedArray(int n, int arr[])
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = i + 1;
    }
}

void generateReverseSortedArray(int n, int arr[])
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = n - i;
    }
}

void generateNearlySortedArray(int n, int arr[])
{
    generateSortedArray(n, arr);

    int numSwaps = (n < 10) ? 1 : n / 10;
    for (int i = 0; i < numSwaps; i++)
    {
        int index1 = rand() % n;
        int index2 = rand() % n;
        while (index1 == index2)
        {
            index2 = rand() % n;
        }

        int temp = arr[index1];
        arr[index1] = arr[index2];
        arr[index2] = temp;
    }
}

void linearSearch(int n, int arr[], int key)
{
    clockStart();
    for (int i = 0; i < n; i++)
    {
        if (key == arr[i])
        {
            printf("Key found at %d", i);
            clockEnd();
            return;
        }
    }
    printf("Key not found");
    clockEnd();
}

void copyArray(int n, int source[], int destination[])
{
    for (int i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}

void complexityCalculator(void (*algo)(int, int[]), int n, int arr[])
{

    int sizes[] = {100, 200, 400, 800, 1600, 3200, 6400, 12800, 25600, 51200, 102400};
    int numSize = 11;
    double result[11][4];

    printf("\n=================================================\n");
    printf("Complexity Analysis\n");
    printf("=================================================\n");

    for (int i = 0; i < 11; i++)
    {
        for (int j = 0; j < 4; j++)
        {

            int n = sizes[i];
            int originalArray[n];
            int tempArray[n];

            switch (j)
            {
            case 0:
                generateRandomArray(n, originalArray);
                break;
            case 1:
                generateSortedArray(n, originalArray);
                break;
            case 2:
                generateReverseSortedArray(n, originalArray);
                break;
            case 3:
                generateNearlySortedArray(n, originalArray);
                break;
            }

            copyArray(n, originalArray, tempArray);
            result[i][j] = measureTime(algo, n, tempArray);

        }
    }
                printComplexityResults(result);

}


void printComplexityResults(double result[11][4])
{
    printf("\n");
    printf("===============================================================\n");
    printf("                  Complexity Analysis Results\n");
    printf("===============================================================\n");

    printf("%-12s %-14s %-14s %-14s %-14s\n",
           "Size", "Random", "Sorted", "Reverse", "Nearly Sorted");

    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < 11; i++)
    {
        int size = 100 * (1 << i);

        printf("%-12d %-14.6f %-14.6f %-14.6f %-14.6f\n",
               size,
               result[i][0],
               result[i][1],
               result[i][2],
               result[i][3]);
    }

    printf("===============================================================\n");
}


double measureTime(void (*algo)(int, int[]), int n, int arr[])
{
    clock_t start = clock();

    algo(n, arr);

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}