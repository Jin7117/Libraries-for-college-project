#include <stdio.h>
void recursiveBinarySearch(int arr[], int low, int high, int key);
void iterativeBinarySearch(int arr[], int n, int key);

int main(){

    int n;
    printf("Enter the number of elements: ");   
    int key;
    scanf("%d", &n);
    int arr[n];
    for (int i = 0; i < n; i++)
    {
        printf("Element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    printf("Enter the key to search: ");
    scanf("%d", &key);
    recursiveBinarySearch(arr, 0, n - 1, key);
    iterativeBinarySearch(arr, n, key);








    return 0;
}

void iterativeBinarySearch(int arr[], int n, int key){
    int temp = 0;
    int low = 0;
    int high = n - 1;
    while (low <= high){
        int mid = (low + high) / 2;
        if (arr[mid] == key){
            printf("Element found at index %d\n", mid);
            return;
        }
        else if (arr[mid] < key){
            low = mid + 1;
        }
        else{
            high = mid - 1;
        }
        
    }
}

void recursiveBinarySearch(int arr[], int low, int high, int key){
    if (low > high){
        printf("Element not found\n");
        return;
    }
    int mid = (low + high) / 2;
    if (arr[mid] == key){
        printf("Element found at index %d\n", mid);
        return;
    }
    else if (arr[mid] < key){
        recursiveBinarySearch(arr, mid + 1, high, key);
    }
    else{
        recursiveBinarySearch(arr, low, mid - 1, key);
    }
}