#include <stdio.h>
#include <stdlib.h>
#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2026-2-60-206"

/* ---------- helper functions for printing results ---------- */
static void showLL(const char *call, long long expected, long long got)
{
    printf("%-26s expected %-19lld got %-19lld %s\n", call, expected, got,
           expected == got ? "PASS" : "FAIL");
}

static void showBool(const char *call, bool expected, bool got)
{
    printf("%-26s expected %-6s got %-6s %s\n", call,
           expected ? "true" : "false", got ? "true" : "false",
           expected == got ? "PASS" : "FAIL");
}

static void freeMatrix(int **m, int rows)
{
    for (int i = 0; i < rows; i++)
        free(m[i]);
    free(m);
}

static void printMatrix(int **m, int N)
{
    for (int u = 0; u < N; u++) {
        printf("  ");
        for (int v = 0; v < N; v++)
            printf("%d ", m[u][v]);
        printf("\n");
    }
}

/* 1 if no self-loops and (for undirected graphs) the matrix is symmetric */
static int matrixIsValid(int **m, int N, int Directed)
{
    for (int u = 0; u < N; u++) {
        if (m[u][u] != 0)
            return 0;
        for (int v = 0; v < N; v++)
            if (!Directed && m[u][v] != m[v][u])
                return 0;
    }
    return 1;
}

/* ---------- Part 3: numberTheory tests ---------- */
static void testGCD(void)
{
    printf("--- GCD tests ---\n");
    showLL("GCD(48, 18)", 6, GCD(48, 18));                       /* normal case */
    showLL("GCD(0, 25)", 25, GCD(0, 25));                        /* one input 0 */
    showLL("GCD(0, 0)", 0, GCD(0, 0));                           /* convention  */
    showLL("GCD(10^18, 10^18 - 1)", 1,
           GCD(1000000000000000000LL, 999999999999999999LL));    /* near 10^18  */
    showLL("GCD(999999999999999999,", 9,
           GCD(999999999999999999LL, 999999999999999990LL));      /* near 10^18  */
    printf("                           999999999999999990)\n");
}

static void testIsPrime(void)
{
    printf("--- isPrime tests ---\n");
    showBool("isPrime(0)", false, isPrime(0));
    showBool("isPrime(1)", false, isPrime(1));
    showBool("isPrime(97)", true, isPrime(97));                  /* small prime     */
    showBool("isPrime(100)", false, isPrime(100));               /* small composite */
    showBool("isPrime(-7)", false, isPrime(-7));                 /* negative        */
    showBool("isPrime(999999999989)", true, isPrime(999999999989LL));   /* near 10^12 */
    showBool("isPrime(999999999999)", false, isPrime(999999999999LL));  /* 3 divides  */
}

static void testNPr(void)
{
    printf("--- nPr tests ---\n");
    showLL("nPr(5, 0)", 1, nPr(5, 0));                           /* r = 0       */
    showLL("nPr(5, 3)", 60, nPr(5, 3));                          /* normal case */
    showLL("nPr(20, 20)", 2432902008176640000LL, nPr(20, 20));   /* n = r = 20  */
    showLL("nPr(3, 5)", 0, nPr(3, 5));                           /* r > n       */
    showLL("nPr(-1, 2)", -1, nPr(-1, 2));                        /* invalid     */
    showLL("nPr(21, 2)", -1, nPr(21, 2));                        /* n too big   */
}

static void testNCr(void)
{
    printf("--- nCr tests ---\n");
    showLL("nCr(10, 0)", 1, nCr(10, 0));                         /* r = 0       */
    showLL("nCr(7, 7)", 1, nCr(7, 7));                           /* r = n       */
    showLL("nCr(10, 3)", 120, nCr(10, 3));                       /* normal case */
    showLL("nCr(60, 30)", 118264581564861424LL, nCr(60, 30));    /* n = 60      */
    showLL("nCr(3, 5)", 0, nCr(3, 5));                           /* r > n       */
    showLL("nCr(4, -1)", -1, nCr(4, -1));                        /* invalid     */
    showLL("nCr(61, 2)", -1, nCr(61, 2));                        /* n too big   */
}

/* ---------- Part 3: graphTheory tests ---------- */
static void testCreateGraph(void)
{
    int N = 5, E = 4;
    printf("--- createGraph(N = %d, E = %d) ---\n", N, E);
    int **edges = createGraph(N, E);
    if (edges == NULL) {
        printf("createGraph returned NULL\n");
        return;
    }
    for (int i = 0; i < E; i++)
        printf("Edge %d: (%d, %d)\n", i, edges[i][0], edges[i][1]);
    freeMatrix(edges, E);
}

static void testUndirected(void)
{
    int N = 5, E = 6;
    for (int run = 1; run <= 2; run++) {
        printf("--- Undirected graph, run %d (N = %d, E = %d) ---\n", run, N, E);
        int **m = createAdjacencyMatrix(N, E, 0);
        if (m == NULL) {
            printf("createAdjacencyMatrix returned NULL\n");
            return;
        }
        printMatrix(m, N);
        printDegree(N, m, 0);

        int sum = 0;                                 /* handshaking lemma */
        for (int u = 0; u < N; u++)
            for (int v = 0; v < N; v++)
                sum += m[u][v];
        printf("Check: sum of degrees = %d, 2E = %d -> %s\n", sum, 2 * E,
               sum == 2 * E ? "OK" : "WRONG");
        printf("Check: symmetric, no self-loops -> %s\n",
               matrixIsValid(m, N, 0) ? "OK" : "WRONG");
        freeMatrix(m, N);
    }
}

static void testDirected(void)
{
    int N = 5, E = 6;
    for (int run = 1; run <= 2; run++) {
        printf("--- Directed graph, run %d (N = %d, E = %d) ---\n", run, N, E);
        int **m = createAdjacencyMatrix(N, E, 1);
        if (m == NULL) {
            printf("createAdjacencyMatrix returned NULL\n");
            return;
        }
        printMatrix(m, N);
        printDegree(N, m, 1);

        int sumOut = 0, sumIn = 0;
        for (int u = 0; u < N; u++) {
            for (int v = 0; v < N; v++) {
                sumOut += m[u][v];                   /* row sums    */
                sumIn  += m[v][u];                   /* column sums */
            }
        }
        printf("Check: sum of out-degrees = %d, sum of in-degrees = %d, E = %d -> %s\n",
               sumOut, sumIn, E, (sumOut == E && sumIn == E) ? "OK" : "WRONG");
        printf("Check: no self-loops -> %s\n",
               matrixIsValid(m, N, 1) ? "OK" : "WRONG");
        freeMatrix(m, N);
    }
}

static void testInvalid(void)
{
    printf("--- Invalid calls ---\n");
    int **a = createAdjacencyMatrix(5, 11, 0);      /* undirected maximum is 10 */
    printf("createAdjacencyMatrix(5, 11, 0)   -> %s\n", a == NULL ? "NULL" : "not NULL");
    int **b = createAdjacencyMatrix(5, 21, 1);      /* directed maximum is 20   */
    printf("createAdjacencyMatrix(5, 21, 1)   -> %s\n", b == NULL ? "NULL" : "not NULL");
    int **c = createAdjacencyMatrix(101, 3, 0);     /* N above 100              */
    printf("createAdjacencyMatrix(101, 3, 0)  -> %s\n", c == NULL ? "NULL" : "not NULL");
    int **d = createAdjacencyMatrix(5, 4, 2);       /* Directed must be 0 or 1  */
    printf("createAdjacencyMatrix(5, 4, 2)    -> %s\n", d == NULL ? "NULL" : "not NULL");
    int **e = createGraph(5, 11);                   /* E above N(N-1)/2         */
    printf("createGraph(5, 11)                -> %s\n", e == NULL ? "NULL" : "not NULL");
    printf("printDegree(5, NULL, 0):\n");
    printDegree(5, a, 0);                           /* a is NULL here           */
}

int main(int argc, char *argv[])
{
    printf("Student ID: %s\n", STUDENT_ID);         /* printed first, every run */

    int which = (argc > 1) ? atoi(argv[1]) : 0;     /* 0 = run every test       */
    if (which == 0 || which == 1) testGCD();
    if (which == 0 || which == 2) testIsPrime();
    if (which == 0 || which == 3) testNPr();
    if (which == 0 || which == 4) testNCr();
    if (which == 0 || which == 5) testCreateGraph();
    if (which == 0 || which == 6) testUndirected();
    if (which == 0 || which == 7) testDirected();
    if (which == 0 || which == 8) testInvalid();
    return 0;
}
