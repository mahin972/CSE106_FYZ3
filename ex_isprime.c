#include <stdio.h>
#include "numberTheory.h"

int main(void)
{
    long long n = 29;
    if (isPrime(n))
        printf("%lld is prime\n", n);
    else
        printf("%lld is not prime\n", n);
    return 0;
}
