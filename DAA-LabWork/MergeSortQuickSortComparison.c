#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void merge(int values[], int temporary[], int left, int middle, int right)
{
    int first = left;
    int second = middle + 1;
    int output = left;

    while (first <= middle && second <= right)
    {
        temporary[output++] = values[first] <= values[second]
            ? values[first++] : values[second++];
    }
    while (first <= middle)
    {
        temporary[output++] = values[first++];
    }
    while (second <= right)
    {
        temporary[output++] = values[second++];
    }
    for (int i = left; i <= right; ++i)
    {
        values[i] = temporary[i];
    }
}

static void mergeSort(int values[], int temporary[], int left, int right)
{
    if (left >= right)
    {
        return;
    }
    int middle = left + (right - left) / 2;
    mergeSort(values, temporary, left, middle);
    mergeSort(values, temporary, middle + 1, right);
    merge(values, temporary, left, middle, right);
}

static void quickSort(int values[], int left, int right)
{
    while (left < right)
    {
        int pivot = values[right];
        int smaller = left - 1;
        for (int i = left; i < right; ++i)
        {
            if (values[i] <= pivot)
            {
                ++smaller;
                int temporary = values[smaller];
                values[smaller] = values[i];
                values[i] = temporary;
            }
        }
        int pivotIndex = smaller + 1;
        int temporary = values[pivotIndex];
        values[pivotIndex] = values[right];
        values[right] = temporary;

        if (pivotIndex - left < right - pivotIndex)
        {
            quickSort(values, left, pivotIndex - 1);
            left = pivotIndex + 1;
        }
        else
        {
            quickSort(values, pivotIndex + 1, right);
            right = pivotIndex - 1;
        }
    }
}

int main(void)
{
    int count;
    printf("Enter the number of elements: ");
    if (scanf("%d", &count) != 1 || count <= 0 || count > 1000000)
    {
        fprintf(stderr, "Enter a value from 1 to 1000000.\n");
        return EXIT_FAILURE;
    }

    size_t bytes = (size_t)count * sizeof(int);
    int *original = malloc(bytes);
    int *mergeValues = malloc(bytes);
    int *quickValues = malloc(bytes);
    int *temporary = malloc(bytes);
    if (original == NULL || mergeValues == NULL ||
        quickValues == NULL || temporary == NULL)
    {
        fprintf(stderr, "Unable to allocate sorting arrays.\n");
        free(original);
        free(mergeValues);
        free(quickValues);
        free(temporary);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < count; ++i)
    {
        if (scanf("%d", &original[i]) != 1)
        {
            fprintf(stderr, "Invalid element.\n");
            free(original);
            free(mergeValues);
            free(quickValues);
            free(temporary);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < count; ++i)
    {
        mergeValues[i] = original[i];
        quickValues[i] = original[i];
    }

    clock_t start = clock();
    mergeSort(mergeValues, temporary, 0, count - 1);
    double mergeTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    quickSort(quickValues, 0, count - 1);
    double quickTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    int sameResult = 1;
    for (int i = 0; i < count; ++i)
    {
        if (mergeValues[i] != quickValues[i])
        {
            sameResult = 0;
            break;
        }
    }

    printf("Merge sort time: %.6f seconds\n", mergeTime);
    printf("Quick sort time: %.6f seconds\n", quickTime);
    printf("Results match: %s\n", sameResult ? "yes" : "no");
    if (count <= 20)
    {
        printf("Sorted values: ");
        for (int i = 0; i < count; ++i)
        {
            printf("%d%s", mergeValues[i], i + 1 == count ? "\n" : " ");
        }
    }

    free(original);
    free(mergeValues);
    free(quickValues);
    free(temporary);
    return sameResult ? EXIT_SUCCESS : EXIT_FAILURE;
}
