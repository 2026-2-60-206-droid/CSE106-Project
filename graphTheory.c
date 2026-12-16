#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include "graphTheory.h"

#define MAX_NODES 100

/* Seeds the random number generator once, the first time a graph is built. */
static void seedOnce(void)
{
    static int seeded = 0;
    if (!seeded) {
        int marker = 0;   /* its address changes between runs (extra variety) */
        srand((unsigned)time(NULL) ^ (unsigned)clock() ^
              (unsigned)(uintptr_t)&marker);
        seeded = 1;
    }
}

/* Frees the first 'rows' rows of m and then m itself. */
static void freeRows(int **m, int rows)
{
    if (m == NULL)
        return;
    for (int i = 0; i < rows; i++)
        free(m[i]);
    free(m);
}

/* Allocates a rows x cols int array filled with zeros; NULL if memory ends. */
static int **allocRows(int rows, int cols)
{
    int slots = (rows > 0) ? rows : 1;          /* never ask malloc for 0 bytes */
    int **m = calloc((size_t)slots, sizeof(int *));
    if (m == NULL)
        return NULL;
    for (int i = 0; i < rows; i++) {
        m[i] = calloc((size_t)cols, sizeof(int));
        if (m[i] == NULL) {
            freeRows(m, i);
            return NULL;
        }
    }
    return m;
}

/*
 * Writes E different random edges into edges[0..E-1][0..1].
 * Every allowed edge (u != v) is listed exactly once, then the first E
 * positions are filled by a partial Fisher-Yates shuffle. So there are no
 * self-loops, no repeats, and the loop always ends. Returns 0, or -1 if
 * memory ran out.
 */
static int pickEdges(int N, int E, int Directed, int **edges)
{
    int total = Directed ? N * (N - 1) : N * (N - 1) / 2;
    int size = (total > 0) ? total : 1;
    int *us = malloc((size_t)size * sizeof(int));
    int *vs = malloc((size_t)size * sizeof(int));
    if (us == NULL || vs == NULL) {
        free(us);
        free(vs);
        return -1;
    }

    int k = 0;
    for (int u = 0; u < N; u++) {
        for (int v = 0; v < N; v++) {
            if (u == v)
                continue;                        /* no self-loops */
            if (!Directed && u > v)
                continue;                        /* (v,u) is the same edge */
            us[k] = u;
            vs[k] = v;
            k++;
        }
    }

    for (int i = 0; i < E; i++) {
        int j = i + rand() % (total - i);        /* random unused position */
        int t = us[i]; us[i] = us[j]; us[j] = t;
        t = vs[i]; vs[i] = vs[j]; vs[j] = t;
        edges[i][0] = us[i];
        edges[i][1] = vs[i];
    }

    free(us);
    free(vs);
    return 0;
}

int **createGraph(int N, int E)
{
    if (N < 1 || N > MAX_NODES || E < 0 || E > N * (N - 1) / 2)
        return NULL;

    seedOnce();
    int **edges = allocRows(E, 2);
    if (edges == NULL)
        return NULL;
    if (pickEdges(N, E, 0, edges) != 0) {
        freeRows(edges, E);
        return NULL;
    }

    for (int i = 0; i < E; i++) {                /* random end-node order */
        if (rand() % 2) {
            int t = edges[i][0];
            edges[i][0] = edges[i][1];
            edges[i][1] = t;
        }
    }
    return edges;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (N < 1 || N > MAX_NODES || (Directed != 0 && Directed != 1))
        return NULL;
    int maxEdges = Directed ? N * (N - 1) : N * (N - 1) / 2;
    if (E < 0 || E > maxEdges)
        return NULL;

    seedOnce();
    int **edges = allocRows(E, 2);               /* temporary edge list */
    int **matrix = allocRows(N, N);
    if (edges == NULL || matrix == NULL || pickEdges(N, E, Directed, edges) != 0) {
        freeRows(edges, E);
        freeRows(matrix, N);
        return NULL;
    }

    for (int i = 0; i < E; i++) {
        int u = edges[i][0], v = edges[i][1];
        matrix[u][v] = 1;
        if (!Directed)
            matrix[v][u] = 1;                    /* keeps it symmetric */
    }
    freeRows(edges, E);
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (N < 1 || N > MAX_NODES || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: printDegree received an invalid input.\n");
        return;
    }
    for (int u = 0; u < N; u++) {
        if (adjMatrix[u] == NULL) {
            printf("Error: printDegree received an invalid matrix.\n");
            return;
        }
    }

    for (int u = 0; u < N; u++) {
        int out = 0, in = 0;
        for (int v = 0; v < N; v++) {
            out += adjMatrix[u][v];              /* row u: edges leaving u */
            in  += adjMatrix[v][u];              /* column u: edges entering u */
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n", u, in, out);
        else
            printf("Node %d: degree = %d\n", u, out);
    }
}
