#include <stdio.h>


void simpleStaircase(int n, char c);
void reverseStaircase(int n, char c);
void hollowStaircase(int n , char c);
void reverseHollowStaircase(int n , char c);
void rightAlignedStaircase(int n, char h);
void rightAlignedReverseStaircase(int n, char h);
void rightAlignedHollowStaircase(int n, char h);
void rightAlignedReverseHollowStaircase(int n, char h);
void diamond(int n, char h);
void hollowDiamond(int n, char h);



int main()
{

    int i;
    printf("Enter the number of rows: ");
    int n;
    scanf("%d", &n);
    char h;
    printf("Enter the character you want to print: ");

    scanf(" %c" , &h);
    simpleStaircase(n , h);
    reverseStaircase(n, h);
    hollowStaircase(n, h);
    rightAlignedReverseStaircase(n, h);

    return 0;
}   

void simpleStaircase(int n, char h)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            printf("%c", h);
        }
        printf("\n");
    }
}

void reverseStaircase(int n, char h)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = n - i + 1; j > 0; j--)
        {
            printf("%c", h);
        }
        printf("\n");
    }
}

void hollowStaircase(int n, char h){
    for (int i= 1; i <= n ; i++ ){
        for (int j = 0 ; j < i ; j++){
            if(j == 0 || j == i -1 || i == n ){
            printf("%c" , h);}
            else{
                printf(" ");
            }

        }
        printf("\n");
    }
}

void reverseHollowStaircase(int n, char h){
    for (int i = 1; i <= n; i++){
        for(int j = n - i +1 ; j > 0 ; j--){
            if(i == 1|| j == 1 || j == n - i + 1){
                printf("%c", h );
            }
            else{
                printf(" ");
            }
        }
        printf("\n");
    }
}

void rightAlignedStaircase(int n, char h){
    for(int i = 1 ; i <= n ; i++ ){
        for(int j = 0; j < n -i ; j++ ){
            printf(" ");
        }   

        for (int k = 0; k < i ; k++){
            printf("%C" , h);
        }
        printf("\n");
    }
}

void rightAlignedReverseStaircase(int n, char h){
    for (int i = 1; i<= n ; i++){
        for(int j = 1; j< i ; j++){
            printf(" ");
        }
        for (int k = n - i + 1 ; k > 0; k-- ){
            printf("%c" , h);
        }
        printf("\n");
    }

}


void rightAlignedHollowStaircase(int n, char h)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= i; j++)
        {
            if (j == 1 || j == i || i == n)
                printf("%c", h);
            else
                printf(" ");
        }

        printf("\n");
    }
}

void rightAlignedReverseHollowStaircase(int n, char h)
{
    for (int i = n; i >= 1; i--)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= i; j++)
        {
            if (j == 1 || j == i || i == n)
                printf("%c", h);
            else
                printf(" ");
        }

        printf("\n");
    }
}

void diamond(int n, char h)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= 2 * i - 1; j++)
            printf("%c", h);

        printf("\n");
    }

    for (int i = n - 1; i >= 1; i--)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= 2 * i - 1; j++)
            printf("%c", h);

        printf("\n");
    }
}

void hollowDiamond(int n, char h)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= 2 * i - 1; j++)
        {
            if (j == 1 || j == 2 * i - 1)
                printf("%c", h);
            else
                printf(" ");
        }

        printf("\n");
    }

    for (int i = n - 1; i >= 1; i--)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= 2 * i - 1; j++)
        {
            if (j == 1 || j == 2 * i - 1)
                printf("%c", h);
            else
                printf(" ");
        }

        printf("\n");
    }
}


