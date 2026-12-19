#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "graphTheory.h"

int main(void)
{
    int N = 4, E = 3, i;
    int **edges;

    srand((unsigned)time(NULL));          /* seed once, at the start */
    edges = createGraph(N, E);
    if (edges == NULL) {                  /* always check for NULL */
        printf("Invalid input\n");
        return 1;
    }
    for (i = 0; i < E; i++)
        printf("Edge %d: %d - %d\n", i, edges[i][0], edges[i][1]);

    for (i = 0; i < E; i++)               /* free every row ... */
        free(edges[i]);
    free(edges);                          /* ... then the array itself */
    return 0;
}
