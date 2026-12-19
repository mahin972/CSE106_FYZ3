/*
 * main.c  -  test program for the numberTheory and graphTheory libraries
 * Course : CSE106 Discrete Mathematics
 * Author : Md.Shahorial Al Mahin (ID: 2026-260-2-202, Section 12)
 *
 * Run with no argument to run every test, or give one test name:
 *   ./project gcd | prime | npr | ncr | graph | undirected | directed | invalid
 * The expected answers were worked out by hand / with Python (math.comb, math.perm,
 * math.gcd), NOT with these libraries.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

/* ---------- helpers for number-theory tests ---------- */

static void checkLL(const char *call, long long expected, long long got)
{
    printf("%-26s expected %-20lld got %-20lld %s\n", call, expected, got,
           expected == got ? "PASS" : "FAIL");
}

static void checkBool(const char *call, bool expected, bool got)
{
    printf("%-26s expected %-20s got %-20s %s\n", call,
           expected ? "true" : "false", got ? "true" : "false",
           expected == got ? "PASS" : "FAIL");
}

/* ---------- number-theory tests ---------- */

static void testGCD(void)
{
    printf("--- GCD tests ---\n");
    checkLL("GCD(48, 18)", 6, GCD(48, 18));                   /* normal case */
    checkLL("GCD(0, 7)", 7, GCD(0, 7));                       /* one input is 0 */
    checkLL("GCD(0, 0)", 0, GCD(0, 0));                       /* convention */
    checkLL("GCD(10^18, 10^18-1000)", 1000,                   /* both near 10^18 */
            GCD(1000000000000000000LL, 999999999999999000LL));
    checkLL("GCD(10^18-1, 10^18-2)", 1,                       /* neighbours */
            GCD(999999999999999999LL, 999999999999999998LL));
}

static void testIsPrime(void)
{
    printf("--- isPrime tests ---\n");
    checkBool("isPrime(0)", false, isPrime(0));
    checkBool("isPrime(1)", false, isPrime(1));
    checkBool("isPrime(-7)", false, isPrime(-7));
    checkBool("isPrime(97)", true, isPrime(97));              /* small prime */
    checkBool("isPrime(91)", false, isPrime(91));             /* 7 * 13 */
    checkBool("isPrime(999999999989)", true,                  /* near 10^12 */
              isPrime(999999999989LL));
    checkBool("isPrime(999999999999)", false,                 /* near 10^12 */
              isPrime(999999999999LL));
}

static void testNPr(void)
{
    printf("--- nPr tests ---\n");
    checkLL("nPr(5, 0)", 1, nPr(5, 0));                       /* r = 0 */
    checkLL("nPr(5, 3)", 60, nPr(5, 3));                      /* normal */
    checkLL("nPr(10, 4)", 5040, nPr(10, 4));                  /* normal */
    checkLL("nPr(20, 20)", 2432902008176640000LL, nPr(20, 20)); /* n = r = 20 */
    checkLL("nPr(3, 5)", 0, nPr(3, 5));                       /* r > n */
    checkLL("nPr(-1, 2)", -1, nPr(-1, 2));                    /* invalid */
    checkLL("nPr(21, 3)", -1, nPr(21, 3));                    /* n too big */
}

static void testNCr(void)
{
    printf("--- nCr tests ---\n");
    checkLL("nCr(7, 0)", 1, nCr(7, 0));                       /* r = 0 */
    checkLL("nCr(7, 7)", 1, nCr(7, 7));                       /* r = n */
    checkLL("nCr(5, 2)", 10, nCr(5, 2));                      /* normal */
    checkLL("nCr(10, 3)", 120, nCr(10, 3));                   /* normal */
    checkLL("nCr(60, 30)", 118264581564861424LL, nCr(60, 30)); /* biggest */
    checkLL("nCr(4, 6)", 0, nCr(4, 6));                       /* r > n */
    checkLL("nCr(-3, 2)", -1, nCr(-3, 2));                    /* invalid */
    checkLL("nCr(61, 2)", -1, nCr(61, 2));                    /* n too big */
}

/* ---------- helpers for graph tests ---------- */

static void printMatrix(int N, int **m)
{
    int u, v;
    for (u = 0; u < N; u++) {
        for (v = 0; v < N; v++)
            printf("%d ", m[u][v]);
        printf("\n");
    }
}

static void freeMatrix(int N, int **m)
{
    int i;
    for (i = 0; i < N; i++)
        free(m[i]);
    free(m);
}

/* Check the handshaking lemma (undirected) or in/out sums (directed). */
static void checkDegreeSums(int N, int E, int **m, int Directed)
{
    int u, v, sumIn = 0, sumOut = 0;
    for (u = 0; u < N; u++)
        for (v = 0; v < N; v++) {
            sumOut += m[u][v];
            sumIn  += m[v][u];
        }
    if (Directed)
        printf("Check: sum in = %d, sum out = %d, E = %d -> %s\n", sumIn, sumOut,
               E, (sumIn == E && sumOut == E) ? "OK" : "WRONG");
    else
        printf("Check: sum of degrees = %d, 2E = %d -> %s\n", sumOut, 2 * E,
               sumOut == 2 * E ? "OK" : "WRONG");
}

/* ---------- graph tests ---------- */

static void testCreateGraph(void)
{
    int N = 5, E = 4, i;
    int **edges = createGraph(N, E);
    printf("--- Test 1: createGraph(5, 4) ---\n");
    if (edges == NULL) { printf("createGraph returned NULL\n"); return; }
    for (i = 0; i < E; i++)
        printf("Edge %d: %d - %d\n", i, edges[i][0], edges[i][1]);
    for (i = 0; i < E; i++)
        free(edges[i]);
    free(edges);
}

static void testUndirected(void)
{
    int N = 5, E = 6, run;
    printf("--- Test 2: undirected, N = 5, E = 6 (two runs) ---\n");
    for (run = 1; run <= 2; run++) {
        int **m = createAdjacencyMatrix(N, E, 0);
        printf("Run %d, adjacency matrix:\n", run);
        printMatrix(N, m);
        printDegree(N, m, 0);
        checkDegreeSums(N, E, m, 0);
        freeMatrix(N, m);
    }
}

static void testDirected(void)
{
    int N = 5, E = 6, run;
    printf("--- Test 3: directed, N = 5, E = 6 (two runs) ---\n");
    for (run = 1; run <= 2; run++) {
        int **m = createAdjacencyMatrix(N, E, 1);
        printf("Run %d, adjacency matrix:\n", run);
        printMatrix(N, m);
        printDegree(N, m, 1);
        checkDegreeSums(N, E, m, 1);
        freeMatrix(N, m);
    }
}

static void testInvalid(void)
{
    printf("--- Test 4: invalid calls ---\n");
    printf("createGraph(5, 11)              -> %s (max E is 10)\n",
           createGraph(5, 11) == NULL ? "NULL" : "NOT NULL");
    printf("createAdjacencyMatrix(5,11,0)   -> %s (max E is 10)\n",
           createAdjacencyMatrix(5, 11, 0) == NULL ? "NULL" : "NOT NULL");
    printf("createAdjacencyMatrix(5,21,1)   -> %s (max E is 20)\n",
           createAdjacencyMatrix(5, 21, 1) == NULL ? "NULL" : "NOT NULL");
    printf("createAdjacencyMatrix(0,0,0)    -> %s (N must be >= 1)\n",
           createAdjacencyMatrix(0, 0, 0) == NULL ? "NULL" : "NOT NULL");
    printf("createAdjacencyMatrix(5,3,2)    -> %s (Directed must be 0 or 1)\n",
           createAdjacencyMatrix(5, 3, 2) == NULL ? "NULL" : "NOT NULL");
    printf("printDegree(5, NULL, 0)         -> ");
    printDegree(5, NULL, 0);
}

/* ---------- main ---------- */

int main(int argc, char *argv[])
{
    const char *which = (argc > 1) ? argv[1] : "all";
    int all = (strcmp(which, "all") == 0);

    srand((unsigned)time(NULL));   /* seed the random generator ONCE here */

    printf("Student ID: 2026-260-2-202 | Md.Shahorial Al Mahin | CSE106 Section 12\n");
    printf("==============================================================\n");

    if (all || strcmp(which, "gcd") == 0)        testGCD();
    if (all || strcmp(which, "prime") == 0)      testIsPrime();
    if (all || strcmp(which, "npr") == 0)        testNPr();
    if (all || strcmp(which, "ncr") == 0)        testNCr();
    if (all || strcmp(which, "graph") == 0)      testCreateGraph();
    if (all || strcmp(which, "undirected") == 0) testUndirected();
    if (all || strcmp(which, "directed") == 0)   testDirected();
    if (all || strcmp(which, "invalid") == 0)    testInvalid();
    return 0;
}
