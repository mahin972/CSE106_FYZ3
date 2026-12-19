/*
 * numberTheory.c
 * Course : CSE106 Discrete Mathematics
 * Author : Md.Shahorial Al Mahin (ID: 2026-260-2-202, Section 12)
 *
 * Function bodies of the numberTheory library.
 */

#include "numberTheory.h"

#define GCD_MAX    1000000000000000000LL   /* 10^18 */
#define PRIME_MAX  1000000000000LL         /* 10^12 */
#define NPR_MAX    20
#define NCR_MAX    60

/* ---------- GCD: Euclidean algorithm (iterative) ---------- */
long long GCD(long long a, long long b)
{
    /* reject values outside 0 .. 10^18 */
    if (a < 0 || b < 0 || a > GCD_MAX || b > GCD_MAX)
        return -1;

    /* Euclid: gcd(a, b) = gcd(b, a mod b). Stop when the remainder is 0.
       If both are 0 the loop never runs and we return 0 (the convention). */
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

/* ---------- isPrime: trial division up to sqrt(n) ---------- */
bool isPrime(long long n)
{
    long long i;

    if (n < 2 || n > PRIME_MAX)     /* not prime, or outside the limit */
        return false;
    if (n <= 3)                     /* 2 and 3 are prime */
        return true;
    if (n % 2 == 0 || n % 3 == 0)   /* remove multiples of 2 and 3 */
        return false;

    /* Every prime above 3 has the form 6k-1 or 6k+1, so we only test
       divisors 5, 7, 11, 13, 17, 19, ... i.e. i and i+2 for i = 5, 11, ...
       We stop when i*i > n, so at most about 170,000 steps for n = 10^12. */
    for (i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

/* ---------- nPr: n * (n-1) * ... * (n-r+1) ---------- */
long long nPr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > NPR_MAX)   /* invalid input */
        return -1;
    if (r > n)                           /* cannot pick more than exist */
        return 0;

    /* Multiply only the r needed factors. The biggest answer is 20! which
       is about 2.4 * 10^18, so it fits in a long long (max about 9.2 * 10^18). */
    for (i = 0; i < r; i++)
        result *= (n - i);

    return result;
}

/* ---------- nCr: multiplicative method, no big factorials ---------- */
long long nCr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > NCR_MAX)   /* invalid input */
        return -1;
    if (r > n)                           /* cannot pick more than exist */
        return 0;

    /* C(n, r) = C(n, n-r), so use the smaller r to do fewer steps. */
    if (r > n - r)
        r = n - r;

    /* After step i, result = C(n-r+i, i), which is always a whole number,
       so the division below is exact. Multiplying first and dividing second
       keeps every intermediate value below about 3.5 * 10^18 for n <= 60,
       so nothing overflows. */
    for (i = 1; i <= r; i++) {
        result = result * (n - r + i) / i;
    }
    return result;
}
