#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>   /* defines bool, true and false for isPrime */

/*
 * GCD - greatest common divisor, computed with the Euclidean algorithm.
 * Parameters : a, b - the two numbers
 * Returns    : the greatest common divisor of a and b; GCD(0, 0) is 0;
 *              -1 if a or b is outside the input limits
 * Limits     : 0 <= a, b <= 10^18
 */
long long GCD(long long a, long long b);

/*
 * isPrime - tests whether a number is prime (trial division up to sqrt(n)).
 * Parameters : n - the number to test
 * Returns    : true if n is prime, otherwise false (also false for n < 2,
 *              including negative values, and for n above the limit)
 * Limits     : 0 <= n <= 10^12
 */
bool isPrime(long long n);

/*
 * nPr - number of permutations of r items taken from n items.
 * Parameters : n - total number of items, r - number of items chosen
 * Returns    : n! / (n - r)!;  0 if r > n;
 *              -1 if n or r is negative, or n is above the limit
 * Limits     : 0 <= r <= n <= 20
 */
long long nPr(int n, int r);

/*
 * nCr - number of combinations of r items taken from n items.
 * Parameters : n - total number of items, r - number of items chosen
 * Returns    : n! / (r! (n - r)!);  0 if r > n;
 *              -1 if n or r is negative, or n is above the limit
 * Limits     : 0 <= r <= n <= 60
 */
long long nCr(int n, int r);

#endif /* NUMBER_THEORY_H */
