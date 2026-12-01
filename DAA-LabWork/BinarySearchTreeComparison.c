#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node
{
    int value;
    struct Node *left;
    struct Node *right;
} Node;

static Node *createNode(int value)
{
    Node *node = malloc(sizeof(*node));
    if (node == NULL)
    {
        fprintf(stderr, "Unable to allocate a tree node.\n");
        exit(EXIT_FAILURE);
    }

    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static Node *insertIterative(Node *root, int value)
{
    Node *node = createNode(value);
    if (root == NULL)
    {
        return node;
    }

    Node *current = root;
    for (;;)
    {
        if (value == current->value)
        {
            free(node);
            return root;
        }

        Node **next = value < current->value ? &current->left : &current->right;
        if (*next == NULL)
        {
            *next = node;
            return root;
        }
        current = *next;
    }
}

static Node *insertRecursive(Node *root, int value)
{
    if (root == NULL)
    {
        return createNode(value);
    }
    if (value < root->value)
    {
        root->left = insertRecursive(root->left, value);
    }
    else if (value > root->value)
    {
        root->right = insertRecursive(root->right, value);
    }
    return root;
}

static Node *searchIterative(Node *root, int value)
{
    while (root != NULL && root->value != value)
    {
        root = value < root->value ? root->left : root->right;
    }
    return root;
}

static Node *searchRecursive(Node *root, int value)
{
    if (root == NULL || root->value == value)
    {
        return root;
    }
    return value < root->value
        ? searchRecursive(root->left, value)
        : searchRecursive(root->right, value);
}

static void freeTree(Node *root)
{
    if (root != NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main(void)
{
    int count;
    printf("Enter the number of values: ");
    if (scanf("%d", &count) != 1 || count <= 0 || count > 5000)
    {
        fprintf(stderr, "Enter a value count from 1 to 5000.\n");
        return EXIT_FAILURE;
    }

    int *values = malloc((size_t)count * sizeof(*values));
    if (values == NULL)
    {
        fprintf(stderr, "Unable to allocate the input values.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < count; ++i)
    {
        if (scanf("%d", &values[i]) != 1)
        {
            fprintf(stderr, "Invalid value.\n");
            free(values);
            return EXIT_FAILURE;
        }
    }

    Node *iterativeRoot = NULL;
    Node *recursiveRoot = NULL;
    clock_t start = clock();
    for (int i = 0; i < count; ++i)
    {
        iterativeRoot = insertIterative(iterativeRoot, values[i]);
    }
    double iterativeBuildTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < count; ++i)
    {
        recursiveRoot = insertRecursive(recursiveRoot, values[i]);
    }
    double recursiveBuildTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    volatile size_t iterativeFound = 0;
    volatile size_t recursiveFound = 0;
    start = clock();
    for (int repeat = 0; repeat < 20; ++repeat)
    {
        for (int i = 0; i < count; ++i)
        {
            iterativeFound += searchIterative(iterativeRoot, values[i]) != NULL;
        }
    }
    double iterativeSearchTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int repeat = 0; repeat < 20; ++repeat)
    {
        for (int i = 0; i < count; ++i)
        {
            recursiveFound += searchRecursive(recursiveRoot, values[i]) != NULL;
        }
    }
    double recursiveSearchTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    printf("Iterative BST build time: %.6f seconds\n", iterativeBuildTime);
    printf("Recursive BST build time: %.6f seconds\n", recursiveBuildTime);
    printf("Iterative BST search time: %.6f seconds (%zu successful searches)\n",
           iterativeSearchTime, (size_t)iterativeFound);
    printf("Recursive BST search time: %.6f seconds (%zu successful searches)\n",
           recursiveSearchTime, (size_t)recursiveFound);

    freeTree(iterativeRoot);
    freeTree(recursiveRoot);
    free(values);
    return EXIT_SUCCESS;
}
