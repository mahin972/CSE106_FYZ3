#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "graphTheory.h"

int main(void)
{
    int N = 4, E = 3, Directed = 0, u, v, i;
    int **m;

    srand((unsigned)time(NULL));          /* seed once, at the start */
    m = createAdjacencyMatrix(N, E, Directed);
    if (m == NULL) {
        printf("Invalid input\n");
        return 1;
    }
    for (u = 0; u < N; u++) {
        for (v = 0; v < N; v++)
            printf("%d ", m[u][v]);
        printf("\n");
    }
    printDegree(N, m, Directed);          /* pass the matrix directly */

    for (i = 0; i < N; i++)               /* free every row ... */
        free(m[i]);
    free(m);                              /* ... then the array itself */
    return 0;
}
