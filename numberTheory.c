#include "numberTheory.h"

#define GCD_LIMIT   1000000000000000000LL   /* 10^18 */
#define PRIME_LIMIT 1000000000000LL         /* 10^12 */
#define NPR_MAX     20
#define NCR_MAX     60

long long GCD(long long a, long long b)
{
    if (a < 0 || b < 0 || a > GCD_LIMIT || b > GCD_LIMIT)
        return -1;                     /* outside the input limits */

    /* Euclidean algorithm: gcd(a, b) = gcd(b, a mod b) until b is 0 */
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;                          /* GCD(0, 0) ends here as 0 */
}

bool isPrime(long long n)
{
    if (n < 2 || n > PRIME_LIMIT)
        return false;
    if (n < 4)
        return true;                   /* 2 and 3 */
    if (n % 2 == 0 || n % 3 == 0)
        return false;

    /* every other prime has the form 6k - 1 or 6k + 1 */
    for (long long i = 5; i <= n / i; i += 6) {   /* i <= n / i means i*i <= n */
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > NPR_MAX)
        return -1;
    if (r > n)
        return 0;

    /* n * (n-1) * ... * (n-r+1); the largest value is 20! which fits */
    long long result = 1;
    for (int i = 0; i < r; i++)
        result *= (n - i);
    return result;
}

long long nCr(int n, int r)
{
    if (n < 0 || r < 0 || n > NCR_MAX)
        return -1;
    if (r > n)
        return 0;

    if (r > n - r)
        r = n - r;                     /* C(n, r) = C(n, n - r): fewer steps */

    /*
     * After step i, result equals C(n - r + i, i), which is always an
     * integer, so the division by i is exact and no fractions appear.
     * We multiply first and divide second, which keeps every value
     * below 9.22 * 10^18 for n <= 60 (checked in the report).
     */
    long long result = 1;
    for (int i = 1; i <= r; i++)
        result = result * (n - r + i) / i;
    return result;
}
