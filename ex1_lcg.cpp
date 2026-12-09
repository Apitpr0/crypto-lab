//lab 6 - Exercise 1 - linear congruential generator
// X(n+1) = (a * X(n) + c) mod m

#include <iostream>
#include <stdint.h>

int main (){
    const uint64_t m = 2147483647ULL;  // 2^31 - 1 (a prime number)
    const uint64_t a = 48271ULL;  // multiplier
    const uint64_t c = 0ULL;  // increment
    uint64_t x = 12345;  // seed (starting value)
    int even = 0, odd = 0;
    printf("First 20 LCG numbers:\n");
    for (int i = 0; i < 20; i++) {
        x = (a * x + c) % m;  // 64-bit so a * x never overflows
        printf("%2d: %llu\n", i, (unsigned long long)x);
        if (x % 2 == 0) {
            even++;
        } else {
            odd++;
        }
    }
    printf("\nEven: %d\n", even);
    printf("Odd : %d\n", odd);
    return 0;
}