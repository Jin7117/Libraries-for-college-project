#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10000
#define MAX_CAPACITY 1000000
#define MAX_DP_CELLS 20000000

typedef struct
{
    int weight;
    int value;
    int index;
} Item;

static int compareRatio(const void *first, const void *second)
{
    const Item *left = first;
    const Item *right = second;
    long double leftRatio = (long double)left->value / left->weight;
    long double rightRatio = (long double)right->value / right->weight;

    if (leftRatio > rightRatio)
    {
        return -1;
    }
    if (leftRatio < rightRatio)
    {
        return 1;
    }
    return left->index - right->index;
}

int main(void)
{
    int itemCount;
    int capacity;
    printf("Enter item count and knapsack capacity: ");
    if (scanf("%d %d", &itemCount, &capacity) != 2 ||
        itemCount <= 0 || itemCount > MAX_ITEMS ||
        capacity < 0 || capacity > MAX_CAPACITY)
    {
        fprintf(stderr, "Invalid item count or capacity.\n");
        return EXIT_FAILURE;
    }

    Item *items = malloc((size_t)itemCount * sizeof(*items));
    Item *byRatio = malloc((size_t)itemCount * sizeof(*byRatio));
    if (items == NULL || byRatio == NULL)
    {
        fprintf(stderr, "Unable to allocate item storage.\n");
        free(items);
        free(byRatio);
        return EXIT_FAILURE;
    }

    printf("Enter each item's weight and value:\n");
    for (int i = 0; i < itemCount; ++i)
    {
        if (scanf("%d %d", &items[i].weight, &items[i].value) != 2 ||
            items[i].weight <= 0 || items[i].value < 0)
        {
            fprintf(stderr, "Weights must be positive and values non-negative.\n");
            free(items);
            free(byRatio);
            return EXIT_FAILURE;
        }
        items[i].index = i;
        byRatio[i] = items[i];
    }

    qsort(byRatio, (size_t)itemCount, sizeof(*byRatio), compareRatio);
    int remainingCapacity = capacity;
    long long greedyValue = 0;
    int *greedySelection = malloc((size_t)itemCount * sizeof(*greedySelection));
    if (greedySelection == NULL)
    {
        fprintf(stderr, "Unable to allocate selection storage.\n");
        free(items);
        free(byRatio);
        return EXIT_FAILURE;
    }
    int greedyCount = 0;
    for (int i = 0; i < itemCount; ++i)
    {
        if (byRatio[i].weight <= remainingCapacity)
        {
            remainingCapacity -= byRatio[i].weight;
            greedyValue += byRatio[i].value;
            greedySelection[greedyCount++] = byRatio[i].index;
        }
    }

    size_t width = (size_t)capacity + 1;
    if ((size_t)(itemCount + 1) > MAX_DP_CELLS / width)
    {
        fprintf(stderr, "The dynamic-programming table would be too large.\n");
        free(items);
        free(byRatio);
        free(greedySelection);
        return EXIT_FAILURE;
    }
    size_t cellCount = (size_t)(itemCount + 1) * width;
    long long *table = calloc(cellCount, sizeof(*table));
    int *dynamicSelection = malloc((size_t)itemCount * sizeof(*dynamicSelection));
    if (table == NULL || dynamicSelection == NULL)
    {
        fprintf(stderr, "Unable to allocate dynamic-programming storage.\n");
        free(items);
        free(byRatio);
        free(greedySelection);
        free(table);
        free(dynamicSelection);
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= itemCount; ++i)
    {
        size_t currentRow = (size_t)i * width;
        size_t previousRow = (size_t)(i - 1) * width;
        for (int currentCapacity = 0; currentCapacity <= capacity;
             ++currentCapacity)
        {
            table[currentRow + currentCapacity] =
                table[previousRow + currentCapacity];
            if (items[i - 1].weight <= currentCapacity)
            {
                long long candidate =
                    table[previousRow + currentCapacity - items[i - 1].weight] +
                    items[i - 1].value;
                if (candidate > table[currentRow + currentCapacity])
                {
                    table[currentRow + currentCapacity] = candidate;
                }
            }
        }
    }

    int dynamicCount = 0;
    int currentCapacity = capacity;
    for (int i = itemCount; i > 0; --i)
    {
        if (table[(size_t)i * width + currentCapacity] !=
            table[(size_t)(i - 1) * width + currentCapacity])
        {
            dynamicSelection[dynamicCount++] = i - 1;
            currentCapacity -= items[i - 1].weight;
        }
    }

    printf("Greedy by value/weight: value %lld, items", greedyValue);
    for (int i = 0; i < greedyCount; ++i)
    {
        printf(" %d", greedySelection[i] + 1);
    }
    printf("\nDynamic programming: value %lld, items",
           table[(size_t)itemCount * width + capacity]);
    for (int i = 0; i < dynamicCount; ++i)
    {
        printf(" %d", dynamicSelection[i] + 1);
    }
    printf("\n");

    free(items);
    free(byRatio);
    free(greedySelection);
    free(dynamicSelection);
    free(table);
    return EXIT_SUCCESS;
}
