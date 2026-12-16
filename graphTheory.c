#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>

static int validGraphInput(int N, int E, int Directed) {
    if (N < 1 || N > 100 || E < 0 || (Directed != 0 && Directed != 1)) return 0;
    long long maxEdges = Directed ? (long long)N * (N - 1) : (long long)N * (N - 1) / 2;
    return E <= maxEdges;
}

static int **allocateMatrix(int rows, int cols) {
    int **matrix = malloc((size_t)rows * sizeof(*matrix));
    if (!matrix) return NULL;
    for (int i = 0; i < rows; ++i) {
        matrix[i] = calloc((size_t)cols, sizeof(**matrix));
        if (!matrix[i]) {
            for (int j = 0; j < i; ++j) free(matrix[j]);
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

int **createGraph(int N, int E) {
    if (N < 1 || N > 100 || E < 0 || (long long)E > (long long)N * (N - 1) / 2) return NULL;
    int total = N * (N - 1) / 2;
    int (*edges)[2] = total ? malloc((size_t)total * sizeof(*edges)) : NULL;
    if (total && !edges) return NULL;
    int k = 0;
    for (int u = 0; u < N; ++u)
        for (int v = u + 1; v < N; ++v) { edges[k][0] = u; edges[k][1] = v; ++k; }
    for (int i = total - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int t0 = edges[i][0], t1 = edges[i][1];
        edges[i][0] = edges[j][0]; edges[i][1] = edges[j][1];
        edges[j][0] = t0; edges[j][1] = t1;
    }
    int **result = E ? malloc((size_t)E * sizeof(*result)) : malloc(sizeof(*result));
    if (!result) { free(edges); return NULL; }
    for (int i = 0; i < E; ++i) {
        result[i] = malloc(2 * sizeof(**result));
        if (!result[i]) {
            for (int j = 0; j < i; ++j) free(result[j]);
            free(result); free(edges); return NULL;
        }
        result[i][0] = edges[i][0]; result[i][1] = edges[i][1];
    }
    free(edges);
    return result;
}

int **createAdjacencyMatrix(int N, int E, int Directed) {
    if (!validGraphInput(N, E, Directed)) return NULL;
    int **matrix = allocateMatrix(N, N);
    if (!matrix) return NULL;
    int total = Directed ? N * (N - 1) : N * (N - 1) / 2;
    int (*edges)[2] = total ? malloc((size_t)total * sizeof(*edges)) : NULL;
    if (total && !edges) { for (int i=0;i<N;++i) free(matrix[i]); free(matrix); return NULL; }
    int k = 0;
    for (int u = 0; u < N; ++u) {
        for (int v = 0; v < N; ++v) {
            if (u == v) continue;
            if (Directed || u < v) { edges[k][0] = u; edges[k][1] = v; ++k; }
        }
    }
    for (int i = total - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int a = edges[i][0], b = edges[i][1];
        edges[i][0] = edges[j][0]; edges[i][1] = edges[j][1];
        edges[j][0] = a; edges[j][1] = b;
    }
    for (int i = 0; i < E; ++i) {
        int u = edges[i][0], v = edges[i][1];
        matrix[u][v] = 1;
        if (!Directed) matrix[v][u] = 1;
    }
    free(edges);
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed) {
    if (N < 1 || N > 100 || !adjMatrix || (Directed != 0 && Directed != 1)) {
        printf("Error: invalid printDegree input.\n");
        return;
    }
    for (int u = 0; u < N; ++u) {
        int in = 0, out = 0;
        for (int v = 0; v < N; ++v) {
            out += adjMatrix[u][v] != 0;
            in += adjMatrix[v][u] != 0;
        }
        if (Directed) printf("Node %d: in-degree = %d, out-degree = %d\n", u, in, out);
        else printf("Node %d: degree = %d\n", u, out);
    }
}
