// Lab 6 - Exercise 3: Blum Blum Shub (BBS) generator
// p = 11, q = 19, n = p * q = 209, seed s = 7
#include <stdio.h>

int main()
{
    int p = 11, q = 19;
    int n = p * q;  // 209

    int s = 7;  // seed

    int x = (s * s) % n;  // X0 = 49

    printf("n = %d, X0 = %d\n\n", n, x);

    printf("  i    Xi   bit\n");

    for (int i = 1; i <= 50; i++)
    {
        x = (x * x) % n;  // Xi = (Xi-1)^2 mod n
        int bit = x % 2;  // output bit = last bit of Xi

        printf("%3d  %4d   %d\n", i, x, bit);
    }

    return 0;
}