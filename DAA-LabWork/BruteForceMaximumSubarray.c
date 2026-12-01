#include <stdio.h>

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

    long long maximumSum = arr[0];
    int bestStart = 0;
    int bestEnd = 0;

    for (int start = 0; start < n; start++)
    {
        long long sum = 0;
        for (int end = start; end < n; end++)
        {
            sum += arr[end];
            if (sum > maximumSum)
            {
                maximumSum = sum;
                bestStart = start;
                bestEnd = end;
            }
        }
    }

    printf("Maximum subarray sum: %lld\n", maximumSum);
    printf("Subarray indices: %d to %d\n", bestStart, bestEnd);
    return 0;
}
