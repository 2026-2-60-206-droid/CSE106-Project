#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/*
 * createGraph - builds a random graph as an edge list.
 * Parameters : N - number of nodes (nodes are 0 .. N-1)
 *              E - number of edges
 * Returns    : a dynamically allocated E x 2 array; row i holds the two end
 *              nodes of edge i. No self-loops, no repeated edges ((u,v) and
 *              (v,u) count as the same edge). NULL if an input is invalid.
 *              The caller must free every row and then the array itself.
 * Limits     : 1 <= N <= 100, 0 <= E <= N(N-1)/2
 */
int **createGraph(int N, int E);

/*
 * createAdjacencyMatrix - builds a random graph as an adjacency matrix.
 * Parameters : N        - number of nodes
 *              E        - number of edges
 *              Directed - 1 for a directed graph, 0 for an undirected one
 * Returns    : a dynamically allocated N x N matrix; entry [u][v] is 1 if
 *              there is an edge from u to v, otherwise 0. Exactly E distinct
 *              edges, no self-loops; an undirected matrix is symmetric.
 *              NULL if an input is invalid.
 *              The caller must free every row and then the matrix itself.
 * Limits     : 1 <= N <= 100; 0 <= E <= N(N-1)/2 if undirected,
 *              0 <= E <= N(N-1) if directed; Directed is 0 or 1
 */
int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * printDegree - prints the degree of every node, one line per node.
 *   Undirected: "Node 0: degree = 2"
 *   Directed  : "Node 0: in-degree = 1, out-degree = 2"
 * Parameters : N         - number of nodes
 *              adjMatrix - N x N adjacency matrix (from createAdjacencyMatrix)
 *              Directed  - 1 for directed, 0 for undirected
 * Returns    : nothing; prints an error message if an input is invalid
 * Limits     : 1 <= N <= 100, adjMatrix not NULL, Directed is 0 or 1
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif /* GRAPH_THEORY_H */
