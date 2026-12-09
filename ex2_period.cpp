// Lab 6 - Exercise 2: LCG Period Detection
// LCG: X(n+1) = (a * X(n) + c) mod m
// m = 2^31 - 1, a = 48271, c = 0, seed = 12345
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define SIZE 100000000

const uint64_t M = 2147483647ULL;
const uint64_t A = 48271ULL;
const uint64_t C = 0ULL;

uint64_t values[SIZE];
uint64_t sorted_copy[SIZE];

// Used by qsort to sort numbers from smallest to largest
int compare(const void *p, const void *q)
{
    uint64_t x = *(const uint64_t *)p;
    uint64_t y = *(const uint64_t *)q;

    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

int main()
{
    uint64_t seed = 12345;
    uint64_t x = seed;

    // 1. Generate and store 100000 values
    for (int i = 0; i < SIZE; i++)
    {
        x = (A * x + C) % M;  // 64-bit multiply, so a * x does not overflow
        values[i] = x;
    }

    printf("Generated %d values.\n", SIZE);
    printf("First value: %llu\n", (unsigned long long)values[0]);
    printf("Last value : %llu\n", (unsigned long long)values[SIZE - 1]);

    // 2. Detect a repeated value.
    // Checking every pair would take 5 billion comparisons, so we sort a
    // copy and compare neighbours instead: equal values end up side by side.
    for (int i = 0; i < SIZE; i++)
        sorted_copy[i] = values[i];

    qsort(sorted_copy, SIZE, sizeof(uint64_t), compare);

    int repeat_found = 0;

    for (int i = 1; i < SIZE; i++)
    {
        if (sorted_copy[i] == sorted_copy[i - 1])
        {
            repeat_found = 1;
            printf("Repeated value found: %llu\n", (unsigned long long)sorted_copy[i]);
            break;
        }
    }

    // 3. Approximate the period
    if (repeat_found)
    {
        // Find the first index where the repeat happens
        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < i; j++)
                if (values[i] == values[j])
                {
                    printf("Period is about %d\n", i - j);
                    return 0;
                }
    }
    else
    {
        printf("No repeated value in the first %d outputs.\n", SIZE);
        printf("So the period is greater than %d.\n", SIZE);
    }

    // Extra: find the exact period by running until the seed comes back.
    // With c = 0 and a prime m, the sequence returns to the seed first.
    // This loops about 2.1 billion times, so it can take a few seconds.
    printf("\nFinding the exact period (please wait a few seconds)...\n");

    x = seed;
    uint64_t period = 0;

    do
    {
        x = (A * x + C) % M;
        period++;
    } while (x != seed);

    printf("Exact period = %llu (theory: m - 1 = %llu)\n",
           (unsigned long long)period, (unsigned long long)(M - 1));

    return 0;
}