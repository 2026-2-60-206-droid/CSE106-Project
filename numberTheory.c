#include "numberTheory.h"

long long GCD(long long a, long long b) {
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

bool isPrime(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (long long d = 3; d <= n / d; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

long long nPr(int n, int r) {
    if (n < 0 || r < 0 || n > 20) return -1;
    if (r > n) return 0;
    long long result = 1;
    for (int i = 0; i < r; ++i) result *= (n - i);
    return result;
}

long long nCr(int n, int r) {
    if (n < 0 || r < 0 || n > 60) return -1;
    if (r > n) return 0;
    if (r > n - r) r = n - r;
    long long result = 1;
    for (int i = 1; i <= r; ++i) {
        long long numerator = n - r + i;
        long long denominator = i;
        long long g = GCD(numerator, denominator);
        numerator /= g;
        denominator /= g;
        g = GCD(result, denominator);
        result /= g;
        denominator /= g;
        result = result * numerator / denominator;
    }
    return result;
}
