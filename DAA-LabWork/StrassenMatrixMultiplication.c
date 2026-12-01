#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DIMENSION 512
#define STRASSEN_THRESHOLD 32

static void multiplyNaive(const long long *first, const long long *second,
                          long long *result, int dimension)
{
    for (int row = 0; row < dimension; ++row)
    {
        for (int column = 0; column < dimension; ++column)
        {
            long long sum = 0;
            for (int k = 0; k < dimension; ++k)
            {
                sum += first[(size_t)row * dimension + k] *
                       second[(size_t)k * dimension + column];
            }
            result[(size_t)row * dimension + column] = sum;
        }
    }
}

static void addMatrices(const long long *first, const long long *second,
                        long long *result, int count, int subtract)
{
    for (int i = 0; i < count; ++i)
    {
        result[i] = first[i] + (subtract ? -second[i] : second[i]);
    }
}

static void copyBlock(const long long *source, long long *destination,
                      int sourceDimension, int rowOffset, int columnOffset,
                      int blockDimension)
{
    for (int row = 0; row < blockDimension; ++row)
    {
        for (int column = 0; column < blockDimension; ++column)
        {
            destination[(size_t)row * blockDimension + column] =
                source[(size_t)(row + rowOffset) * sourceDimension +
                       column + columnOffset];
        }
    }
}

static void writeBlock(long long *destination, const long long *source,
                       int destinationDimension, int rowOffset,
                       int columnOffset, int blockDimension)
{
    for (int row = 0; row < blockDimension; ++row)
    {
        for (int column = 0; column < blockDimension; ++column)
        {
            destination[(size_t)(row + rowOffset) * destinationDimension +
                       column + columnOffset] =
                source[(size_t)row * blockDimension + column];
        }
    }
}

static void strassenMultiply(const long long *first, const long long *second,
                             long long *result, int dimension)
{
    if (dimension <= STRASSEN_THRESHOLD)
    {
        multiplyNaive(first, second, result, dimension);
        return;
    }

    int half = dimension / 2;
    size_t blockSize = (size_t)half * half;
    long long *scratch = calloc(17 * blockSize, sizeof(*scratch));
    if (scratch == NULL)
    {
        fprintf(stderr, "Unable to allocate Strassen workspace.\n");
        exit(EXIT_FAILURE);
    }

    long long *a11 = scratch;
    long long *a12 = a11 + blockSize;
    long long *a21 = a12 + blockSize;
    long long *a22 = a21 + blockSize;
    long long *b11 = a22 + blockSize;
    long long *b12 = b11 + blockSize;
    long long *b21 = b12 + blockSize;
    long long *b22 = b21 + blockSize;
    long long *m1 = b22 + blockSize;
    long long *m2 = m1 + blockSize;
    long long *m3 = m2 + blockSize;
    long long *m4 = m3 + blockSize;
    long long *m5 = m4 + blockSize;
    long long *m6 = m5 + blockSize;
    long long *m7 = m6 + blockSize;
    long long *temporary1 = m7 + blockSize;
    long long *temporary2 = temporary1 + blockSize;

    copyBlock(first, a11, dimension, 0, 0, half);
    copyBlock(first, a12, dimension, 0, half, half);
    copyBlock(first, a21, dimension, half, 0, half);
    copyBlock(first, a22, dimension, half, half, half);
    copyBlock(second, b11, dimension, 0, 0, half);
    copyBlock(second, b12, dimension, 0, half, half);
    copyBlock(second, b21, dimension, half, 0, half);
    copyBlock(second, b22, dimension, half, half, half);

    addMatrices(a11, a22, temporary1, (int)blockSize, 0);
    addMatrices(b11, b22, temporary2, (int)blockSize, 0);
    strassenMultiply(temporary1, temporary2, m1, half);

    addMatrices(a21, a22, temporary1, (int)blockSize, 0);
    strassenMultiply(temporary1, b11, m2, half);

    addMatrices(b12, b22, temporary2, (int)blockSize, 1);
    strassenMultiply(a11, temporary2, m3, half);

    addMatrices(b21, b11, temporary2, (int)blockSize, 1);
    strassenMultiply(a22, temporary2, m4, half);

    addMatrices(a11, a12, temporary1, (int)blockSize, 0);
    strassenMultiply(temporary1, b22, m5, half);

    addMatrices(a21, a11, temporary1, (int)blockSize, 1);
    addMatrices(b11, b12, temporary2, (int)blockSize, 0);
    strassenMultiply(temporary1, temporary2, m6, half);

    addMatrices(a12, a22, temporary1, (int)blockSize, 1);
    addMatrices(b21, b22, temporary2, (int)blockSize, 0);
    strassenMultiply(temporary1, temporary2, m7, half);

    for (size_t i = 0; i < blockSize; ++i)
    {
        temporary1[i] = m1[i] + m4[i] - m5[i] + m7[i];
        temporary2[i] = m3[i] + m5[i];
    }
    writeBlock(result, temporary1, dimension, 0, 0, half);
    writeBlock(result, temporary2, dimension, 0, half, half);

    for (size_t i = 0; i < blockSize; ++i)
    {
        temporary1[i] = m2[i] + m4[i];
        temporary2[i] = m1[i] - m2[i] + m3[i] + m6[i];
    }
    writeBlock(result, temporary1, dimension, half, 0, half);
    writeBlock(result, temporary2, dimension, half, half, half);
    free(scratch);
}

int main(void)
{
    int dimension;
    printf("Enter the square matrix dimension (1-%d): ", MAX_DIMENSION);
    if (scanf("%d", &dimension) != 1 ||
        dimension <= 0 || dimension > MAX_DIMENSION)
    {
        fprintf(stderr, "Invalid matrix dimension.\n");
        return EXIT_FAILURE;
    }

    size_t inputSize = (size_t)dimension * dimension;
    long long *first = malloc(inputSize * sizeof(*first));
    long long *second = malloc(inputSize * sizeof(*second));
    long long *traditional = calloc(inputSize, sizeof(*traditional));
    int paddedDimension = 1;
    while (paddedDimension < dimension)
    {
        paddedDimension *= 2;
    }
    size_t paddedSize = (size_t)paddedDimension * paddedDimension;
    long long *paddedFirst = calloc(paddedSize, sizeof(*paddedFirst));
    long long *paddedSecond = calloc(paddedSize, sizeof(*paddedSecond));
    long long *strassen = calloc(paddedSize, sizeof(*strassen));
    if (first == NULL || second == NULL || traditional == NULL ||
        paddedFirst == NULL || paddedSecond == NULL || strassen == NULL)
    {
        fprintf(stderr, "Unable to allocate matrix storage.\n");
        free(first);
        free(second);
        free(traditional);
        free(paddedFirst);
        free(paddedSecond);
        free(strassen);
        return EXIT_FAILURE;
    }

    printf("Enter the first matrix:\n");
    for (size_t i = 0; i < inputSize; ++i)
    {
        if (scanf("%lld", &first[i]) != 1)
        {
            fprintf(stderr, "Invalid matrix entry.\n");
            free(first);
            free(second);
            free(traditional);
            free(paddedFirst);
            free(paddedSecond);
            free(strassen);
            return EXIT_FAILURE;
        }
    }
    printf("Enter the second matrix:\n");
    for (size_t i = 0; i < inputSize; ++i)
    {
        if (scanf("%lld", &second[i]) != 1)
        {
            fprintf(stderr, "Invalid matrix entry.\n");
            free(first);
            free(second);
            free(traditional);
            free(paddedFirst);
            free(paddedSecond);
            free(strassen);
            return EXIT_FAILURE;
        }
    }

    for (int row = 0; row < dimension; ++row)
    {
        for (int column = 0; column < dimension; ++column)
        {
            paddedFirst[(size_t)row * paddedDimension + column] =
                first[(size_t)row * dimension + column];
            paddedSecond[(size_t)row * paddedDimension + column] =
                second[(size_t)row * dimension + column];
        }
    }

    clock_t start = clock();
    multiplyNaive(first, second, traditional, dimension);
    double traditionalTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    start = clock();
    strassenMultiply(paddedFirst, paddedSecond, strassen, paddedDimension);
    double strassenTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    int sameResult = 1;
    for (int row = 0; row < dimension; ++row)
    {
        for (int column = 0; column < dimension; ++column)
        {
            if (traditional[(size_t)row * dimension + column] !=
                strassen[(size_t)row * paddedDimension + column])
            {
                sameResult = 0;
            }
        }
    }

    printf("Traditional multiplication time: %.6f seconds\n", traditionalTime);
    printf("Strassen multiplication time: %.6f seconds\n", strassenTime);
    printf("Results match: %s\n", sameResult ? "yes" : "no");
    if (dimension <= 10)
    {
        printf("Product matrix:\n");
        for (int row = 0; row < dimension; ++row)
        {
            for (int column = 0; column < dimension; ++column)
            {
                printf("%lld%s", traditional[(size_t)row * dimension + column],
                       column + 1 == dimension ? "\n" : " ");
            }
        }
    }

    free(first);
    free(second);
    free(traditional);
    free(paddedFirst);
    free(paddedSecond);
    free(strassen);
    return sameResult ? EXIT_SUCCESS : EXIT_FAILURE;
}
