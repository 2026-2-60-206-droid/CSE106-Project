#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

static void freeRows(int **a, int rows) {
    if (!a) return;
    for (int i = 0; i < rows; ++i) free(a[i]);
    free(a);
}

int main(void) {
    printf("Student ID: 2026-2-60-206 | Amina | Section 12\n");
    srand((unsigned)time(NULL)); /* Seed once in the client program. */

    puts("\n[Number theory tests]");
    printf("GCD(48,18) expected 6 -> %lld\n", GCD(48,18));
    printf("GCD(0,25) expected 25 -> %lld\n", GCD(0,25));
    printf("GCD(999999999999999999,999999999999999998) expected 1 -> %lld\n", GCD(999999999999999999LL,999999999999999998LL));
    printf("isPrime(1) expected 0 -> %d\n", isPrime(1));
    printf("isPrime(97) expected 1 -> %d\n", isPrime(97));
    printf("isPrime(100) expected 0 -> %d\n", isPrime(100));
    printf("isPrime(999999999989) expected 1 -> %d\n", isPrime(999999999989LL));
    printf("nPr(5,0) expected 1 -> %lld\n", nPr(5,0));
    printf("nPr(5,2) expected 20 -> %lld\n", nPr(5,2));
    printf("nPr(20,20) expected 2432902008176640000 -> %lld\n", nPr(20,20));
    printf("nPr(-1,2) expected -1 -> %lld\n", nPr(-1,2));
    printf("nCr(6,0) expected 1 -> %lld\n", nCr(6,0));
    printf("nCr(6,2) expected 15 -> %lld\n", nCr(6,2));
    printf("nCr(60,30) expected 118264581564861424 -> %lld\n", nCr(60,30));
    printf("nCr(4,7) expected 0 -> %lld\n", nCr(4,7));
    printf("nCr(-2,1) expected -1 -> %lld\n", nCr(-2,1));

    puts("\n[createGraph: N=5, E=4]");
    int **edges = createGraph(5,4);
    if (!edges) puts("Allocation/input error");
    else { for (int i=0;i<4;++i) printf("Edge %d: %d -- %d\n",i,edges[i][0],edges[i][1]); freeRows(edges,4); }

    for (int run=1; run<=2; ++run) {
        printf("\n[Undirected graph run %d: N=5, E=6]\n",run);
        int **m = createAdjacencyMatrix(5,6,0);
        if (!m) puts("Allocation/input error");
        else {
            int sum=0;
            for (int i=0;i<5;++i) { for(int j=0;j<5;++j) printf("%d ",m[i][j]); puts(""); }
            printDegree(5,m,0);
            for(int i=0;i<5;++i) for(int j=0;j<5;++j) sum += m[i][j];
            printf("Handshaking check: sum of degrees = %d; 2E = 12\n",sum);
            freeRows(m,5);
        }
    }
    for (int run=1; run<=2; ++run) {
        printf("\n[Directed graph run %d: N=5, E=6]\n",run);
        int **m = createAdjacencyMatrix(5,6,1);
        if (!m) puts("Allocation/input error");
        else {
            int inSum=0,outSum=0;
            for (int i=0;i<5;++i) { for(int j=0;j<5;++j) printf("%d ",m[i][j]); puts(""); }
            printDegree(5,m,1);
            for(int i=0;i<5;++i) for(int j=0;j<5;++j) { outSum += m[i][j]; inSum += m[j][i]; }
            printf("Directed check: sum in-degrees = %d; sum out-degrees = %d; E = 6\n",inSum,outSum);
            freeRows(m,5);
        }
    }
    puts("\n[Invalid graph input]");
    int **bad = createAdjacencyMatrix(5,11,0);
    printf("createAdjacencyMatrix(5,11,0) expected NULL -> %s\n",bad==NULL?"NULL":"not NULL");
    printDegree(0,NULL,0);
    return 0;
}
