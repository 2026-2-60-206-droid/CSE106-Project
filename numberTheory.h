#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H
#include <stdbool.h>

/* Returns gcd(a,b) using Euclid; 0<=a,b<=10^18; GCD(0,0)=0. */
long long GCD(long long a, long long b);
/* Returns true iff n is prime; n must be in [0,10^12]; values below 2 are false. */
bool isPrime(long long n);
/* Returns nPr; 0<=r<=n<=20; returns 0 if r>n and -1 for invalid negative/oversize n. */
long long nPr(int n, int r);
/* Returns nCr; 0<=r<=n<=60; returns 0 if r>n and -1 for invalid negative/oversize n. */
long long nCr(int n, int r);
#endif
