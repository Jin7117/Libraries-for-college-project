#include <stdio.h>

void quickSort(int arr[], int low, int high)
{
    if (low >= high)
    {
        return;
    }

    int pivot = arr[high];
    int smaller = low - 1;

    for (int i = low; i < high; i++)
    {
        if (arr[i] <= pivot)
        {
            smaller++;
            int temp = arr[smaller];
            arr[smaller] = arr[i];
            arr[i] = temp;
        }
    }

    int pivotIndex = smaller + 1;
    int temp = arr[pivotIndex];
    arr[pivotIndex] = arr[high];
    arr[high] = temp;

    quickSort(arr, low, pivotIndex - 1);
    quickSort(arr, pivotIndex + 1, high);
}

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main()
{
    int n;
    printf("Enter the number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Please enter a positive number of elements.\n");
        return 1;
    }

    int arr[n];
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++)
    {
        if (scanf("%d", &arr[i]) != 1)
        {
            printf("Invalid element.\n");
            return 1;
        }
    }

    quickSort(arr, 0, n - 1);
    printf("Sorted array: ");
    printArray(arr, n);
    return 0;
}
