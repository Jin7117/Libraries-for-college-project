#include <stdio.h>

int bubbleSort(int start[] , int array[], int n)
{

    for (int i = 0; i < n; i++)
    {

        for (int j = 0; j < n - i - 1; j++)
        {
            if (array[j] > array[j + 1])
            {
                array[j] += array[j + 1];
                array[j + 1] = array[j] - array[j + 1];
                array[j] -= array[j + 1];

                start[j] += start[j + 1];
                start[j + 1] = start[j] - start[j + 1];
                start[j] -= start[j + 1];

            }
        }
    }

   
  
    for (int i = 0; i < n; i++)
    {
        printf("%d ", start[i]);
    }
      printf("\n");

     for (int i = 0; i < n; i++)
    {
        printf("%d ", array[i]);
    }
     printf("\n");

}

int main()
{
    int n;
    printf("enter size of array:");
    scanf("%d", &n);
    int start[n];
    int finish[n];

    for (int i=0; i<n ; i++){
        printf("Enter start time of Activity %d: ", i);
        scanf("%d" , &start[i]);
        printf("Enter end time of Activity %d: ", i);
        scanf("%d" , &finish[i]);
    }

    
    bubbleSort(start,finish,n);

   

    printf("selected activities: A1 ");

    int Currenttime = finish[0];
     for (int i = 1; i < n; i++) {
        if (start[i] >= Currenttime) {
            printf("A%d ", i + 1);
            Currenttime = finish[i];
        }       
    }





    return 0;
}
