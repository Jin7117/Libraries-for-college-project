#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100000
#define MAX_TARGET 1000000

int main(void)
{
    int itemCount;
    int target;
    printf("Enter item count and target sum: ");
    if (scanf("%d %d", &itemCount, &target) != 2 ||
        itemCount < 0 || itemCount > MAX_ITEMS ||
        target < 0 || target > MAX_TARGET)
    {
        fprintf(stderr, "Invalid item count or target.\n");
        return EXIT_FAILURE;
    }

    int *values = malloc((size_t)(itemCount > 0 ? itemCount : 1) *
                         sizeof(*values));
    int *previousSum = malloc(((size_t)target + 1) * sizeof(*previousSum));
    int *chosenItem = malloc(((size_t)target + 1) * sizeof(*chosenItem));
    unsigned char *reachable =
        calloc((size_t)target + 1, sizeof(*reachable));
    if (values == NULL || previousSum == NULL ||
        chosenItem == NULL || reachable == NULL)
    {
        fprintf(stderr, "Unable to allocate subset-sum storage.\n");
        free(values);
        free(previousSum);
        free(chosenItem);
        free(reachable);
        return EXIT_FAILURE;
    }

    printf("Enter %d positive values:\n", itemCount);
    for (int i = 0; i < itemCount; ++i)
    {
        if (scanf("%d", &values[i]) != 1 || values[i] <= 0)
        {
            fprintf(stderr, "Values must be positive integers.\n");
            free(values);
            free(previousSum);
            free(chosenItem);
            free(reachable);
            return EXIT_FAILURE;
        }
    }

    reachable[0] = 1;
    for (int i = 0; i < itemCount; ++i)
    {
        if (values[i] <= target)
        {
            for (int sum = target; sum >= values[i]; --sum)
            {
                if (!reachable[sum] && reachable[sum - values[i]])
                {
                    reachable[sum] = 1;
                    previousSum[sum] = sum - values[i];
                    chosenItem[sum] = i;
                }
            }
        }
    }

    if (reachable[target])
    {
        printf("A subset with sum %d exists.\n", target);
        printf("Selected values:");
        int sum = target;
        while (sum > 0)
        {
            int item = chosenItem[sum];
            printf(" %d", values[item]);
            sum = previousSum[sum];
        }
        printf("\n");
    }
    else
    {
        printf("No subset sums to %d.\n", target);
    }

    free(values);
    free(previousSum);
    free(chosenItem);
    free(reachable);
    return EXIT_SUCCESS;
}
