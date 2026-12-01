#include <stdio.h>

#define MAX_FIBONACCI_INDEX 93

unsigned long long fibonacci(int n, unsigned long long memo[])
{
    if (n <= 1)
    {
        return (unsigned long long)n;
    }

    if (memo[n] == 0)
    {
        memo[n] = fibonacci(n - 1, memo) + fibonacci(n - 2, memo);
    }
    return memo[n];
}

int main()
{
    int n;
    unsigned long long memo[MAX_FIBONACCI_INDEX + 1] = {0};

    printf("Enter the Fibonacci index (0-%d): ", MAX_FIBONACCI_INDEX);
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX_FIBONACCI_INDEX)
    {
        printf("Please enter an index from 0 to %d.\n", MAX_FIBONACCI_INDEX);
        return 1;
    }

    printf("Fibonacci number at index %d: %llu\n", n, fibonacci(n, memo));
    return 0;
}
