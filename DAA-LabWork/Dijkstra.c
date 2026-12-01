#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 2000
#define MAX_EDGES 2000000

int main(void)
{
    int vertexCount;
    int edgeCount;
    int source;
    printf("Enter vertex count, edge count, and source (vertices numbered from 0): ");
    if (scanf("%d %d %d", &vertexCount, &edgeCount, &source) != 3 ||
        vertexCount <= 0 || vertexCount > MAX_VERTICES ||
        edgeCount < 0 || edgeCount > MAX_EDGES ||
        source < 0 || source >= vertexCount)
    {
        fprintf(stderr, "Invalid graph size or source.\n");
        return EXIT_FAILURE;
    }

    size_t matrixSize = (size_t)vertexCount * vertexCount;
    long long *weights = malloc(matrixSize * sizeof(*weights));
    long long *distance = malloc((size_t)vertexCount * sizeof(*distance));
    int *visited = calloc((size_t)vertexCount, sizeof(*visited));
    if (weights == NULL || distance == NULL || visited == NULL)
    {
        fprintf(stderr, "Unable to allocate graph storage.\n");
        free(weights);
        free(distance);
        free(visited);
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < matrixSize; ++i)
    {
        weights[i] = LLONG_MAX;
    }

    for (int i = 0; i < edgeCount; ++i)
    {
        int from;
        int to;
        int weight;
        if (scanf("%d %d %d", &from, &to, &weight) != 3 ||
            from < 0 || from >= vertexCount ||
            to < 0 || to >= vertexCount || weight < 0)
        {
            fprintf(stderr, "Edges need valid vertices and non-negative weights.\n");
            free(weights);
            free(distance);
            free(visited);
            return EXIT_FAILURE;
        }
        size_t edge = (size_t)from * vertexCount + to;
        if (weight < weights[edge])
        {
            weights[edge] = weight;
        }
    }

    for (int vertex = 0; vertex < vertexCount; ++vertex)
    {
        distance[vertex] = LLONG_MAX;
    }
    distance[source] = 0;

    clock_t start = clock();
    for (int iteration = 0; iteration < vertexCount; ++iteration)
    {
        int current = -1;
        for (int vertex = 0; vertex < vertexCount; ++vertex)
        {
            if (!visited[vertex] &&
                (current == -1 || distance[vertex] < distance[current]))
            {
                current = vertex;
            }
        }
        if (current == -1 || distance[current] == LLONG_MAX)
        {
            break;
        }
        visited[current] = 1;
        for (int next = 0; next < vertexCount; ++next)
        {
            long long weight = weights[(size_t)current * vertexCount + next];
            if (weight != LLONG_MAX &&
                distance[current] <= LLONG_MAX - weight &&
                distance[current] + weight < distance[next])
            {
                distance[next] = distance[current] + weight;
            }
        }
    }
    double elapsed = (double)(clock() - start) / CLOCKS_PER_SEC;

    printf("Dijkstra time: %.6f seconds\n", elapsed);
    for (int vertex = 0; vertex < vertexCount; ++vertex)
    {
        if (distance[vertex] == LLONG_MAX)
        {
            printf("Distance to %d: unreachable\n", vertex);
        }
        else
        {
            printf("Distance to %d: %lld\n", vertex, distance[vertex]);
        }
    }

    free(weights);
    free(distance);
    free(visited);
    return EXIT_SUCCESS;
}
