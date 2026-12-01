#include <stdio.h>

typedef struct
{
    long long sum;
    int start;
    int end;
} SubarrayResult;

SubarrayResult maximumSubarray(int arr[], int low, int high)
{
    if (low == high)
    {
        SubarrayResult result = {arr[low], low, high};
        return result;
    }

    int mid = low + (high - low) / 2;
    SubarrayResult left = maximumSubarray(arr, low, mid);
    SubarrayResult right = maximumSubarray(arr, mid + 1, high);

    long long leftSum = arr[mid];
    long long sum = 0;
    int crossStart = mid;
    for (int i = mid; i >= low; i--)
    {
        sum += arr[i];
        if (sum > leftSum)
        {
            leftSum = sum;
            crossStart = i;
        }
    }

    long long rightSum = arr[mid + 1];
    sum = 0;
    int crossEnd = mid + 1;
    for (int i = mid + 1; i <= high; i++)
    {
        sum += arr[i];
        if (sum > rightSum)
        {
            rightSum = sum;
            crossEnd = i;
        }
    }

    SubarrayResult crossing = {leftSum + rightSum, crossStart, crossEnd};
    if (left.sum >= right.sum && left.sum >= crossing.sum)
    {
        return left;
    }
    if (right.sum >= crossing.sum)
    {
        return right;
    }
    return crossing;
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

    SubarrayResult result = maximumSubarray(arr, 0, n - 1);
    printf("Maximum subarray sum: %lld\n", result.sum);
    printf("Subarray indices: %d to %d\n", result.start, result.end);
    return 0;
}
