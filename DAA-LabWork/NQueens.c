#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEENS 15

typedef struct
{
    int size;
    int *rowByColumn;
    int *firstSolution;
    unsigned char *usedRows;
    unsigned char *usedDescendingDiagonals;
    unsigned char *usedAscendingDiagonals;
    unsigned long long solutionCount;
} SearchState;

static void searchSolutions(SearchState *state, int column)
{
    if (column == state->size)
    {
        ++state->solutionCount;
        if (state->solutionCount == 1)
        {
            for (int i = 0; i < state->size; ++i)
            {
                state->firstSolution[i] = state->rowByColumn[i];
            }
        }
        return;
    }

    for (int row = 0; row < state->size; ++row)
    {
        int descending = row - column + state->size - 1;
        int ascending = row + column;
        if (!state->usedRows[row] &&
            !state->usedDescendingDiagonals[descending] &&
            !state->usedAscendingDiagonals[ascending])
        {
            state->rowByColumn[column] = row;
            state->usedRows[row] = 1;
            state->usedDescendingDiagonals[descending] = 1;
            state->usedAscendingDiagonals[ascending] = 1;
            searchSolutions(state, column + 1);
            state->usedRows[row] = 0;
            state->usedDescendingDiagonals[descending] = 0;
            state->usedAscendingDiagonals[ascending] = 0;
        }
    }
}

int main(void)
{
    SearchState state = {0};
    printf("Enter board size (1-%d): ", MAX_QUEENS);
    if (scanf("%d", &state.size) != 1 ||
        state.size <= 0 || state.size > MAX_QUEENS)
    {
        fprintf(stderr, "Invalid board size.\n");
        return EXIT_FAILURE;
    }

    size_t diagonalCount = (size_t)state.size * 2 - 1;
    state.rowByColumn = malloc((size_t)state.size * sizeof(*state.rowByColumn));
    state.firstSolution =
        malloc((size_t)state.size * sizeof(*state.firstSolution));
    state.usedRows = calloc((size_t)state.size, sizeof(*state.usedRows));
    state.usedDescendingDiagonals =
        calloc(diagonalCount, sizeof(*state.usedDescendingDiagonals));
    state.usedAscendingDiagonals =
        calloc(diagonalCount, sizeof(*state.usedAscendingDiagonals));
    if (state.rowByColumn == NULL || state.firstSolution == NULL ||
        state.usedRows == NULL || state.usedDescendingDiagonals == NULL ||
        state.usedAscendingDiagonals == NULL)
    {
        fprintf(stderr, "Unable to allocate search storage.\n");
        free(state.rowByColumn);
        free(state.firstSolution);
        free(state.usedRows);
        free(state.usedDescendingDiagonals);
        free(state.usedAscendingDiagonals);
        return EXIT_FAILURE;
    }

    searchSolutions(&state, 0);
    printf("Number of solutions: %llu\n", state.solutionCount);
    if (state.solutionCount > 0)
    {
        printf("One solution (Q = queen, . = empty):\n");
        for (int row = 0; row < state.size; ++row)
        {
            for (int column = 0; column < state.size; ++column)
            {
                printf("%c%s", state.firstSolution[column] == row ? 'Q' : '.',
                       column + 1 == state.size ? "\n" : " ");
            }
        }
    }

    free(state.rowByColumn);
    free(state.firstSolution);
    free(state.usedRows);
    free(state.usedDescendingDiagonals);
    free(state.usedAscendingDiagonals);
    return EXIT_SUCCESS;
}
