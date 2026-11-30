#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include "algorithmtoolkit.h"

void takeInputArray(int n, int arr[])
{

    for (int i = 0; i < n; i++)
    {
        printf("Enter %d element : ", i + 1);
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid input!\n");
            arr[i] = 0;
        }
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
}

void selectionSort(int n, int arr[])
{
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
}

void insertionSort(int n, int arr[])
{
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
}


static void mergeSortRecursive(int leftIndex, int rightIndex, int arr[], int temp[])
{
    if (rightIndex - leftIndex <= 1)
        return;

    int mid = leftIndex + (rightIndex - leftIndex) / 2;
    mergeSortRecursive(leftIndex, mid, arr, temp);
    mergeSortRecursive(mid, rightIndex, arr, temp);

    int i = leftIndex;
    int j = mid;
    int k = leftIndex;

    while (i < mid && j < rightIndex)
    {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i < mid)
        temp[k++] = arr[i++];

    while (j < rightIndex)
        temp[k++] = arr[j++];

    for (int index = leftIndex; index < rightIndex; index++)
        arr[index] = temp[index];
}

void mergeSort(int n, int arr[])
{
    if (n <= 1)
        return;

    int *temp = (int *)malloc((size_t)n * sizeof(int));
    if (temp == NULL)
        return;

    mergeSortRecursive(0, n, arr, temp);
    free(temp);
}

static int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;

            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

static void quickSortRecursive(int n, int arr[])
{
    if (n <= 1)
        return;

    int pivot = partition(arr, 0, n - 1);

    quickSortRecursive(pivot, arr);
    quickSortRecursive(n - pivot - 1, arr + pivot + 1);
}

void quickSort(int n, int arr[])
{
    quickSortRecursive(n, arr);
}


static clock_t startTime;

void clockStart(void)
{   
    startTime = clock();
}

void clockEnd(void)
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
    if (n <= 0)
        return;

    generateSortedArray(n, arr);

    if (n == 1)
        return;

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
void generateKnapsackArray(int n, int arr[][2])
{   
  
    for (int i = 0; i < n; i++)
    {
        arr[i][0] = rand() % 100; // weight
        arr[i][1] = rand() % 100; // profit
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

void complexityCalculator(void (*algo)(int, int[]))
{

    int sizes[] = {100, 200, 400, 800, 1600, 3200, 6400, 12800, 25600, 51200, 102400};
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
                  const char *caseNames[] = {"Random", "Sorted", "Reverse", "Nearly Sorted"};
    printf("\nEstimated time complexity:\n");
    for (int j = 0; j < 4; j++)
    {
        double column[11];
        for (int i = 0; i < 11; i++)
            column[i] = result[i][j];
        printf("  %-14s %s\n", caseNames[j], guessComplexity(sizes, column, 11));
    }
}




void printComplexityResults(double result[11][4])
{
    const int sizes[] = {100, 200, 400, 800, 1600, 3200, 6400, 12800, 25600, 51200, 102400};
    double columnTimes[11];

    printf("\n");
    printf("                  Complexity Analysis Results\n");

    printf("%-12s %-14s %-14s %-14s %-14s\n",
           "Size", "Random", "Sorted", "Reverse", "Nearly Sorted");


    for (int i = 0; i < 11; i++)
    {
        printf("%-12d %-14.6f %-14.6f %-14.6f %-14.6f\n",
               sizes[i],
               result[i][0],
               result[i][1],
               result[i][2],
               result[i][3]);
    }

    printf("\nEstimated complexity by input pattern:\n");
    for (int column = 0; column < 4; column++)
    {
        for (int row = 0; row < 11; row++)
            columnTimes[row] = result[row][column];

        printf("%-14s %s\n",
               column == 0 ? "Random" :
               column == 1 ? "Sorted" :
               column == 2 ? "Reverse" : "Nearly Sorted",
               guessComplexity(sizes, columnTimes, 11));
    }

}

const char *guessComplexity(const int sizes[], const double times[], int count)
{
    static const char *names[] = {
        "O(1)", "O(log n)", "O(n)", "O(n log n)", "O(n^2)", "O(n^3)"
    };
    int usableCount = 0;

    for (int i = 0; i < count; i++)
    {
        if (times[i] >= 0.005)
            usableCount++;
    }

    if (usableCount < 3)
        return "too fast to measure";

    int best = -1;
    double bestSpread = 1e300;

    for (int candidate = 0; candidate < 6; candidate++)
    {
        double sum = 0.0;
        double sumSq = 0.0;

        for (int i = 0; i < count; i++)
        {
            if (times[i] < 0.005)
                continue;

            double n = sizes[i];
            double f;

            switch (candidate)
            {
            case 0: f = 1.0; break;
            case 1: f = log2(n); break;
            case 2: f = n; break;
            case 3: f = n * log2(n); break;
            case 4: f = n * n; break;
            default: f = n * n * n; break;
            }

            double logScale = log(times[i] / f);
            sum += logScale;
            sumSq += logScale * logScale;
        }

        double mean = sum / usableCount;
        double spread = sumSq / usableCount - mean * mean;
        if (spread < bestSpread)
        {
            bestSpread = spread;
            best = candidate;
        }
    }

    return names[best];
}


double measureTime(void (*algo)(int, int[]), int n, int arr[])
{
    clock_t start = clock();

    algo(n, arr);

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}

void binarySearch(int n, int arr[], int key)
{
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            printf("Array is not sorted. Binary search requires a sorted array.");
            return;
        }
    }

    clockStart();
    int left = 0;
    int right = n - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] == key)
        {
            printf("Key found at %d", mid);
            clockEnd();
            return;
        }
        else if (arr[mid] < key)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    printf("Key not found");
    clockEnd();
}