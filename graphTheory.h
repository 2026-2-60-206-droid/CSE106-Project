#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/* Allocates E rows of two node IDs for a simple undirected graph; 1<=N<=100 and 0<=E<=N(N-1)/2. Free each row, then the outer pointer. */
int **createGraph(int N, int E);
/* Allocates an N-by-N adjacency matrix; Directed is 0 or 1; edge limits follow the graph type. Free each row, then the outer pointer. */
int **createAdjacencyMatrix(int N, int E, int Directed);
/* Prints each node's degree (or in/out-degree); validates inputs and prints an error on invalid input. */
void printDegree(int N, int **adjMatrix, int Directed);
#endif
