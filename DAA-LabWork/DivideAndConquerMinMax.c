#include <stdio.h>

typedef struct
{
    int minimum;
    int maximum;
} MinMax;

MinMax findMinMax(int arr[], int low, int high)
{
    MinMax result;

    if (low == high)
    {
        result.minimum = arr[low];
        result.maximum = arr[low];
        return result;
    }

    if (high == low + 1)
    {
        if (arr[low] < arr[high])
        {
            result.minimum = arr[low];
            result.maximum = arr[high];
        }
        else
        {
            result.minimum = arr[high];
            result.maximum = arr[low];
        }
        return result;
    }

    int mid = low + (high - low) / 2;
    MinMax left = findMinMax(arr, low, mid);
    MinMax right = findMinMax(arr, mid + 1, high);

    result.minimum = left.minimum < right.minimum ? left.minimum : right.minimum;
    result.maximum = left.maximum > right.maximum ? left.maximum : right.maximum;
    return result;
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

    MinMax result = findMinMax(arr, 0, n - 1);
    printf("Minimum value: %d\n", result.minimum);
    printf("Maximum value: %d\n", result.maximum);
    return 0;
}
