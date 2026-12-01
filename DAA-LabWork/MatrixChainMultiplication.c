#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_MATRICES 200
#define MAX_DIMENSION 10000

static void printParenthesization(const int split[], int size, int first, int last)
{
    if (first == last)
    {
        printf("A%d", first + 1);
        return;
    }

    int middle = split[(size_t)first * size + last];
    printf("(");
    printParenthesization(split, size, first, middle);
    printParenthesization(split, size, middle + 1, last);
    printf(")");
}

int main(void)
{
    int matrixCount;
    printf("Enter the number of matrices (1-%d): ", MAX_MATRICES);
    if (scanf("%d", &matrixCount) != 1 ||
        matrixCount <= 0 || matrixCount > MAX_MATRICES)
    {
        fprintf(stderr, "Invalid matrix count.\n");
        return EXIT_FAILURE;
    }

    int *dimensions = malloc((size_t)(matrixCount + 1) * sizeof(*dimensions));
    size_t tableSize = (size_t)matrixCount * matrixCount;
    long long *cost = calloc(tableSize, sizeof(*cost));
    int *split = malloc(tableSize * sizeof(*split));
    if (dimensions == NULL || cost == NULL || split == NULL)
    {
        fprintf(stderr, "Unable to allocate matrix-chain tables.\n");
        free(dimensions);
        free(cost);
        free(split);
        return EXIT_FAILURE;
    }

    printf("Enter %d dimensions:\n", matrixCount + 1);
    for (int i = 0; i <= matrixCount; ++i)
    {
        if (scanf("%d", &dimensions[i]) != 1 ||
            dimensions[i] <= 0 || dimensions[i] > MAX_DIMENSION)
        {
            fprintf(stderr, "Dimensions must be from 1 to %d.\n", MAX_DIMENSION);
            free(dimensions);
            free(cost);
            free(split);
            return EXIT_FAILURE;
        }
    }

    for (int length = 2; length <= matrixCount; ++length)
    {
        for (int first = 0; first + length <= matrixCount; ++first)
        {
            int last = first + length - 1;
            size_t cell = (size_t)first * matrixCount + last;
            cost[cell] = LLONG_MAX;
            for (int middle = first; middle < last; ++middle)
            {
                long long multiplicationCost =
                    (long long)dimensions[first] *
                    dimensions[middle + 1] *
                    dimensions[last + 1];
                long long candidate =
                    cost[(size_t)first * matrixCount + middle] +
                    cost[(size_t)(middle + 1) * matrixCount + last] +
                    multiplicationCost;
                if (candidate < cost[cell])
                {
                    cost[cell] = candidate;
                    split[cell] = middle;
                }
            }
        }
    }

    long long leftToRightCost = 0;
    for (int i = 1; i < matrixCount; ++i)
    {
        leftToRightCost += (long long)dimensions[0] *
                           dimensions[i] * dimensions[i + 1];
    }

    printf("Optimal multiplication cost: %lld scalar multiplications\n",
           cost[matrixCount - 1]);
    printf("Left-to-right multiplication cost: %lld scalar multiplications\n",
           leftToRightCost);
    printf("Optimal parenthesization: ");
    printParenthesization(split, matrixCount, 0, matrixCount - 1);
    printf("\n");

    free(dimensions);
    free(cost);
    free(split);
    return EXIT_SUCCESS;
}
