#include <stdio.h>
#include "numberTheory.h"

int main(void)
{
    printf("nPr(6, 2) = %lld\n", nPr(6, 2));
    printf("nCr(6, 2) = %lld\n", nCr(6, 2));
    printf("nCr(61, 2) = %lld  (invalid, n is above 60)\n", nCr(61, 2));
    return 0;
}
