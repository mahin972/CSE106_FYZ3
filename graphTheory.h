/*
 * graphTheory.h
 * Course : CSE106 Discrete Mathematics
 * Author : Md.Shahorial Al Mahin (ID: 2026-260-2-202, Section 12)
 *
 * Header file of the graphTheory library.
 * It contains prototypes only. The function bodies are in graphTheory.c.
 * Nodes are numbered 0, 1, ..., N-1.
 */

#ifndef GRAPHTHEORY_H    /* include guard: stops "defined twice" errors */
#define GRAPHTHEORY_H

/*
 * createGraph - makes a random graph and returns its edge list.
 * Parameters : N - number of nodes, E - number of edges.
 * Returns    : an E x 2 array (int **). Row i holds the two end nodes of
 *              edge i. The edges are random, have no self-loops and no
 *              repeated edges (u,v and v,u count as the same edge).
 *              Returns NULL if the input is invalid or memory runs out.
 * Limits     : 1 <= N <= 100, 0 <= E <= N(N-1)/2
 * Memory     : the caller must free every row, then the array itself.
 */
int **createGraph(int N, int E);

/*
 * createAdjacencyMatrix - makes a random graph as an adjacency matrix.
 * Parameters : N - number of nodes, E - number of edges,
 *              Directed - 1 for a directed graph, 0 for an undirected graph.
 * Returns    : an N x N array (int **). Entry [u][v] is 1 if there is an
 *              edge from u to v, otherwise 0. An undirected matrix is
 *              symmetric. No self-loops, no repeated edges.
 *              Returns NULL if the input is invalid or memory runs out.
 * Limits     : 1 <= N <= 100, Directed is 0 or 1,
 *              0 <= E <= N(N-1)/2 if undirected, 0 <= E <= N(N-1) if directed
 * Memory     : the caller must free every row, then the array itself.
 */
int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * printDegree - prints the degree of every node, one line per node.
 * Parameters : N - number of nodes, adjMatrix - an N x N adjacency matrix
 *              (for example from createAdjacencyMatrix),
 *              Directed - 1 for directed, 0 for undirected.
 * Returns    : nothing (void). Prints an error message if the input is
 *              invalid (N out of range, adjMatrix NULL, Directed not 0/1).
 * Limits     : 1 <= N <= 100, Directed is 0 or 1
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif /* GRAPHTHEORY_H */
