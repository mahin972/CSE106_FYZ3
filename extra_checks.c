/*
 * extra_checks.c - extra verification written in C (not required by the project).
 * It compares the library with independent C code:
 *   - nCr  against Pascal's triangle  (C(n,r) = C(n-1,r-1) + C(n-1,r))
 *   - nPr  against C(n,r) * r!
 *   - isPrime against a sieve of Eratosthenes
 *   - the largest graph sizes (edge count, no self-loops, symmetry)
 *
 * Run from the tests folder:
 *   gcc -Wall -Wextra -I../src -o extra_checks extra_checks.c ../src/numberTheory.c ../src/graphTheory.c
 *   ./extra_checks
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

static long long pascal[61][61];     /* pascal[n][r] = C(n, r) */

static void freeMatrix(int N, int **m)
{
    int i;
    for (i = 0; i < N; i++)
        free(m[i]);
    free(m);
}

int main(void)
{
    int n, r, i, u, v, bad = 0, count = 0;

    /* ---- nCr and nPr against independent calculations ---- */
    for (n = 0; n <= 60; n++) {
        pascal[n][0] = 1;
        for (r = 1; r <= n; r++)
            pascal[n][r] = pascal[n - 1][r - 1] + (r <= n - 1 ? pascal[n - 1][r] : 0);
    }
    for (n = 0; n <= 60; n++)
        for (r = 0; r <= n; r++) {
            count++;
            if (nCr(n, r) != pascal[n][r]) { bad++; printf("nCr mismatch (%d,%d)\n", n, r); }
        }
    for (n = 0; n <= 20; n++) {
        long long rFact = 1;                       /* r! */
        for (r = 0; r <= n; r++) {
            if (r > 0) rFact *= r;
            count++;
            if (nPr(n, r) != pascal[n][r] * rFact) { bad++; printf("nPr mismatch (%d,%d)\n", n, r); }
        }
    }
    printf("nPr/nCr: %d inputs compared, %d mismatches\n", count, bad);

    /* ---- isPrime against a sieve, from -5 to 2,000,000 ---- */
    {
        int M = 2000000;
        char *composite = calloc(M + 1, 1);
        if (composite == NULL) return 1;
        bad = 0;
        for (i = 2; (long long)i * i <= M; i++)
            if (!composite[i])
                for (v = i * i; v <= M; v += i)
                    composite[v] = 1;
        for (i = -5; i <= M; i++)
            if (isPrime(i) != (i >= 2 && !composite[i]))
                bad++;
        printf("isPrime: -5..%d compared with a sieve, %d mismatches\n", M, bad);
        free(composite);
    }

    /* ---- speed at the upper limit ---- */
    {
        clock_t c0 = clock();
        bool a = isPrime(999999999989LL);
        printf("isPrime(999999999989) = %s, time = %.4f s\n", a ? "true" : "false",
               (double)(clock() - c0) / CLOCKS_PER_SEC);
    }

    /* ---- largest graphs ---- */
    srand((unsigned)time(NULL));
    {
        int N = 100, sum, loops, sym, **m;

        m = createAdjacencyMatrix(N, N * (N - 1) / 2, 0);
        sum = loops = 0; sym = 1;
        for (u = 0; u < N; u++) {
            loops += m[u][u];
            for (v = 0; v < N; v++) {
                sum += m[u][v];
                if (m[u][v] != m[v][u]) sym = 0;
            }
        }
        printf("undirected N=100 E=4950: sum=%d (expect 9900), self-loops=%d, symmetric=%d\n", sum, loops, sym);
        freeMatrix(N, m);

        m = createAdjacencyMatrix(N, N * (N - 1), 1);
        sum = loops = 0;
        for (u = 0; u < N; u++) {
            loops += m[u][u];
            for (v = 0; v < N; v++)
                sum += m[u][v];
        }
        printf("directed   N=100 E=9900: sum=%d (expect 9900), self-loops=%d\n", sum, loops);
        freeMatrix(N, m);
    }
    return 0;
}
