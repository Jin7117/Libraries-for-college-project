#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 2000
#define MAX_EDGES 2000000

typedef struct
{
    int from;
    int to;
    int weight;
} Edge;

static void printDistances(const long long distance[], int count)
{
    for (int vertex = 0; vertex < count; ++vertex)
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
}

static int runDijkstra(const Edge edges[], int edgeCount, int vertexCount,
                       int source, long long distance[])
{
    size_t matrixSize = (size_t)vertexCount * vertexCount;
    long long *weights = malloc(matrixSize * sizeof(*weights));
    int *visited = calloc((size_t)vertexCount, sizeof(*visited));
    if (weights == NULL || visited == NULL)
    {
        free(weights);
        free(visited);
        return 0;
    }
    for (size_t i = 0; i < matrixSize; ++i)
    {
        weights[i] = LLONG_MAX;
    }
    for (int i = 0; i < edgeCount; ++i)
    {
        size_t cell = (size_t)edges[i].from * vertexCount + edges[i].to;
        if (edges[i].weight < weights[cell])
        {
            weights[cell] = edges[i].weight;
        }
    }
    for (int vertex = 0; vertex < vertexCount; ++vertex)
    {
        distance[vertex] = LLONG_MAX;
    }
    distance[source] = 0;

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

    free(weights);
    free(visited);
    return 1;
}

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

    Edge *edges = malloc((size_t)(edgeCount > 0 ? edgeCount : 1) * sizeof(*edges));
    long long *bellmanDistance =
        malloc((size_t)vertexCount * sizeof(*bellmanDistance));
    long long *dijkstraDistance =
        malloc((size_t)vertexCount * sizeof(*dijkstraDistance));
    if (edges == NULL || bellmanDistance == NULL || dijkstraDistance == NULL)
    {
        fprintf(stderr, "Unable to allocate graph storage.\n");
        free(edges);
        free(bellmanDistance);
        free(dijkstraDistance);
        return EXIT_FAILURE;
    }

    int hasNegativeEdge = 0;
    for (int i = 0; i < edgeCount; ++i)
    {
        if (scanf("%d %d %d", &edges[i].from, &edges[i].to,
                  &edges[i].weight) != 3 ||
            edges[i].from < 0 || edges[i].from >= vertexCount ||
            edges[i].to < 0 || edges[i].to >= vertexCount)
        {
            fprintf(stderr, "Invalid edge.\n");
            free(edges);
            free(bellmanDistance);
            free(dijkstraDistance);
            return EXIT_FAILURE;
        }
        hasNegativeEdge |= edges[i].weight < 0;
    }

    for (int vertex = 0; vertex < vertexCount; ++vertex)
    {
        bellmanDistance[vertex] = LLONG_MAX;
    }
    bellmanDistance[source] = 0;

    clock_t start = clock();
    for (int iteration = 1; iteration < vertexCount; ++iteration)
    {
        int changed = 0;
        for (int i = 0; i < edgeCount; ++i)
        {
            Edge edge = edges[i];
            if (bellmanDistance[edge.from] != LLONG_MAX)
            {
                long long candidate = bellmanDistance[edge.from] + edge.weight;
                if (candidate < bellmanDistance[edge.to])
                {
                    bellmanDistance[edge.to] = candidate;
                    changed = 1;
                }
            }
        }
        if (!changed)
        {
            break;
        }
    }
    double bellmanTime = (double)(clock() - start) / CLOCKS_PER_SEC;

    int negativeCycle = 0;
    for (int i = 0; i < edgeCount; ++i)
    {
        Edge edge = edges[i];
        if (bellmanDistance[edge.from] != LLONG_MAX &&
            bellmanDistance[edge.from] + edge.weight < bellmanDistance[edge.to])
        {
            negativeCycle = 1;
            break;
        }
    }

    printf("Bellman-Ford time: %.6f seconds\n", bellmanTime);
    if (negativeCycle)
    {
        printf("A negative-weight cycle is reachable from the source.\n");
    }
    else
    {
        printDistances(bellmanDistance, vertexCount);
        if (hasNegativeEdge)
        {
            printf("Dijkstra comparison skipped because the graph has negative edges.\n");
        }
        else
        {
            start = clock();
            int success = runDijkstra(edges, edgeCount, vertexCount, source,
                                      dijkstraDistance);
            double dijkstraTime = (double)(clock() - start) / CLOCKS_PER_SEC;
            if (!success)
            {
                fprintf(stderr, "Unable to allocate Dijkstra workspace.\n");
                free(edges);
                free(bellmanDistance);
                free(dijkstraDistance);
                return EXIT_FAILURE;
            }

            int sameDistances = 1;
            for (int vertex = 0; vertex < vertexCount; ++vertex)
            {
                if (bellmanDistance[vertex] != dijkstraDistance[vertex])
                {
                    sameDistances = 0;
                    break;
                }
            }
            printf("Dijkstra time: %.6f seconds\n", dijkstraTime);
            printf("Shortest-path results match: %s\n",
                   sameDistances ? "yes" : "no");
        }
    }

    free(edges);
    free(bellmanDistance);
    free(dijkstraDistance);
    return EXIT_SUCCESS;
}
