/*
 * numberTheory.h
 * Course : CSE106 Discrete Mathematics
 * Author : Md.Shahorial Al Mahin (ID: 2026-260-2-202, Section 12)
 *
 * Header file of the numberTheory library.
 * It contains prototypes only. The function bodies are in numberTheory.c.
 */

#ifndef NUMBERTHEORY_H   /* include guard: stops "defined twice" errors */
#define NUMBERTHEORY_H

#include <stdbool.h>     /* needed because isPrime returns bool */

/*
 * GCD - greatest common divisor (Euclidean algorithm).
 * Parameters : a, b - the two numbers.
 * Returns    : the greatest common divisor of a and b.
 *              GCD(0, 0) returns 0 by convention.
 *              Returns -1 if a or b is outside the limits.
 * Limits     : 0 <= a, b <= 10^18
 */
long long GCD(long long a, long long b);

/*
 * isPrime - checks whether a number is prime.
 * Parameters : n - the number to test.
 * Returns    : true if n is prime, otherwise false.
 *              Any n less than 2 (including negative values) gives false.
 *              n above the limit also gives false (it is not tested).
 * Limits     : 0 <= n <= 10^12
 */
bool isPrime(long long n);

/*
 * nPr - number of permutations of r items taken from n items.
 * Parameters : n - total items, r - items chosen.
 * Returns    : n! / (n-r)!
 *              0  if r > n
 *              -1 if n or r is negative, or n is above the limit.
 * Limits     : 0 <= r <= n <= 20
 */
long long nPr(int n, int r);

/*
 * nCr - number of combinations of r items taken from n items.
 * Parameters : n - total items, r - items chosen.
 * Returns    : n! / (r! * (n-r)!)
 *              0  if r > n
 *              -1 if n or r is negative, or n is above the limit.
 * Limits     : 0 <= r <= n <= 60
 */
long long nCr(int n, int r);

#endif /* NUMBERTHEORY_H */
