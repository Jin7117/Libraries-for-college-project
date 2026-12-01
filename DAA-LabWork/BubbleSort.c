#include <stdio.h>
void printarray(int arr[], int size);
void bubblesort(int arr[], int n);

int main()
{
    int n;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int arr[n]; 

    printf("Enter %d elements:\n", n);

    for (int i = 0; i < n; i++)
    {
        printf("Element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }
    bubblesort(arr, n);
    printarray(arr, n);
}

void printarray(int arr[], int size)
{
    int i;
    for (i = 0; i < size; i++)
    {
        printf("%d", arr[i]);
    }
    printf("\n");
}
void bubblesort(int arr[], int n)
{
    int i, j, temp;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
        printf("Pass %d: ", i + 1);
        printarray(arr, n);
    }
}