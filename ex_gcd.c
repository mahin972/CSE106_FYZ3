#include <stdio.h>
#include "numberTheory.h"

int main(void)
{
    printf("GCD(84, 36) = %lld\n", GCD(84, 36));
    printf("GCD(0, 0)   = %lld\n", GCD(0, 0));
    return 0;
}
