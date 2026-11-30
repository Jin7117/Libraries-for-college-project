#ifndef ALGORITHMTOOLKIT_H
#define ALGORITHMTOOLKIT_H


void takeInputArray(int n, int arr[]);
void printArray(int n, int arr[]);

void generateRandomArray(int n, int arr[]);
void generateSortedArray(int n, int arr[]);
void generateReverseSortedArray(int n, int arr[]);
void generateNearlySortedArray(int n, int arr[]);
void generateKnapsackArray(int n, int arr[][2]);

void copyArray(int n, int source[], int destination[]);
void complexityCalculator(void (*algo)(int, int[]));
void printComplexityResults(double result[11][4]);
const char *guessComplexity(const int sizes[], const double times[], int count);

// Basic sorting algorithms
void bubbleSort(int n, int arr[]);
void selectionSort(int n, int arr[]);
void insertionSort(int n, int arr[]);
void mergeSort(int n, int arr[]);
void quickSort(int n, int arr[]);

void clockStart(void);
void clockEnd(void);
double measureTime(void (*algo)(int, int[]), int n, int arr[]);

// Searching algorithms
void linearSearch(int n, int arr[], int key);
void binarySearch(int n, int arr[], int key);

#endif
