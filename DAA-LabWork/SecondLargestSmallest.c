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

    int smallest = arr[0];
    int largest = arr[0];
    int secondSmallest = 0;
    int secondLargest = 0;
    int hasSecondSmallest = 0;
    int hasSecondLargest = 0;

    for (int i = 1; i < n; i++)
    {
        if (arr[i] < smallest)
        {
            secondSmallest = smallest;
            hasSecondSmallest = 1;
            smallest = arr[i];
        }
        else if (arr[i] > smallest &&
                 (!hasSecondSmallest || arr[i] < secondSmallest))
        {
            secondSmallest = arr[i];
            hasSecondSmallest = 1;
        }

        if (arr[i] > largest)
        {
            secondLargest = largest;
            hasSecondLargest = 1;
            largest = arr[i];
        }
        else if (arr[i] < largest &&
                 (!hasSecondLargest || arr[i] > secondLargest))
        {
            secondLargest = arr[i];
            hasSecondLargest = 1;
        }
    }

    if (hasSecondSmallest)
    {
        printf("Second-smallest distinct value: %d\n", secondSmallest);
    }
    else
    {
        printf("There is no second-smallest distinct value.\n");
    }

    if (hasSecondLargest)
    {
        printf("Second-largest distinct value: %d\n", secondLargest);
    }
    else
    {
        printf("There is no second-largest distinct value.\n");
    }

    return 0;
}
