/*
 * graphTheory.c
 * Course : CSE106 Discrete Mathematics
 * Author : Md.Shahorial Al Mahin (ID: 2026-260-2-202, Section 12)
 *
 * Function bodies of the graphTheory library.
 * Note: this library never calls srand(). The user's program seeds the
 * random number generator once (see the user manual).
 */

#include <stdio.h>
#include <stdlib.h>
#include "graphTheory.h"

#define MAX_NODES 100

/* ---------- small helper functions (private to this file) ---------- */

/* Free the first 'rows' rows of a 2D array and then the array itself. */
static void freeRows(int **a, int rows)
{
    int i;
    for (i = 0; i < rows; i++)
        free(a[i]);
    free(a);
}

/* Largest number of edges allowed for N nodes. */
static int maxEdges(int N, int Directed)
{
    return Directed ? N * (N - 1) : N * (N - 1) / 2;
}

/* ---------- createGraph ---------- */
int **createGraph(int N, int E)
{
    int **edges;
    char *used;          /* used[u*N+v] = 1 once the edge u-v has been chosen */
    int count = 0, i;

    if (N < 1 || N > MAX_NODES || E < 0 || E > maxEdges(N, 0))
        return NULL;

    /* Allocate the E x 2 array. We always ask for at least 1 slot so that
       E = 0 still gives a non-NULL (empty) result. */
    edges = malloc((E > 0 ? E : 1) * sizeof(int *));
    used  = calloc((size_t)N * N, sizeof(char));
    if (edges == NULL || used == NULL) {
        free(edges);
        free(used);
        return NULL;
    }
    for (i = 0; i < E; i++) {
        edges[i] = malloc(2 * sizeof(int));
        if (edges[i] == NULL) {          /* out of memory: clean up */
            freeRows(edges, i);
            free(used);
            return NULL;
        }
    }

    /* Pick random node pairs until we have E different edges.
       - u == v is skipped      -> no self-loops
       - used[][] already 1     -> no repeated edges
       Since E <= N(N-1)/2, enough different edges always exist, so the
       loop always finishes. */
    while (count < E) {
        int u = rand() % N;
        int v = rand() % N;
        if (u == v || used[u * N + v])
            continue;
        used[u * N + v] = 1;
        used[v * N + u] = 1;             /* (u,v) and (v,u) are the same edge */
        edges[count][0] = u;
        edges[count][1] = v;
        count++;
    }

    free(used);
    return edges;
}

/* ---------- createAdjacencyMatrix ---------- */
int **createAdjacencyMatrix(int N, int E, int Directed)
{
    int **matrix;
    int count = 0, i;

    if (N < 1 || N > MAX_NODES || (Directed != 0 && Directed != 1) ||
        E < 0 || E > maxEdges(N, Directed))
        return NULL;

    /* Allocate an N x N matrix filled with 0 (calloc sets memory to zero). */
    matrix = malloc(N * sizeof(int *));
    if (matrix == NULL)
        return NULL;
    for (i = 0; i < N; i++) {
        matrix[i] = calloc(N, sizeof(int));
        if (matrix[i] == NULL) {         /* out of memory: clean up */
            freeRows(matrix, i);
            return NULL;
        }
    }

    /* Pick random node pairs until we have E different edges. */
    while (count < E) {
        int u = rand() % N;
        int v = rand() % N;
        if (u == v || matrix[u][v] == 1) /* self-loop or repeated edge */
            continue;
        matrix[u][v] = 1;
        if (!Directed)
            matrix[v][u] = 1;            /* keep the matrix symmetric */
        count++;
    }
    return matrix;
}

/* ---------- printDegree ---------- */
void printDegree(int N, int **adjMatrix, int Directed)
{
    int u, v;

    if (N < 1 || N > MAX_NODES || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: printDegree got invalid input "
               "(need 1 <= N <= 100, a non-NULL matrix and Directed 0 or 1).\n");
        return;
    }

    for (u = 0; u < N; u++) {
        int outDeg = 0, inDeg = 0;
        for (v = 0; v < N; v++) {
            outDeg += adjMatrix[u][v];   /* row u    = edges leaving u  */
            inDeg  += adjMatrix[v][u];   /* column u = edges entering u */
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n", u, inDeg, outDeg);
        else
            printf("Node %d: degree = %d\n", u, outDeg);
    }
}
