// Lab 6 - Exercise 6: Trivium stream cipher
// Follows the lab sheet pseudocode exactly. The state is stored one bit
// per array element, using indexes 1..288 so the code matches s1..s288.
//
// Bit order used: K1 is the leftmost (most significant) bit of the key hex,
// IV1 is the leftmost bit of the IV hex, and z1 is printed as the leftmost
// bit of the keystream hex.
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

uint8_t s[289];  // s[1] .. s[288]; s[0] is not used

// Turn a 20-digit hex string into 80 bits, leftmost bit first
void hex_to_bits(const char *hex, uint8_t bits[])
{
    for (int i = 0; i < 20; i++)
    {
        char ch = hex[i];
        int v;

        if (ch >= '0' && ch <= '9')
            v = ch - '0';
        else if (ch >= 'A' && ch <= 'F')
            v = ch - 'A' + 10;
        else
            v = ch - 'a' + 10;

        for (int b = 0; b < 4; b++)
            bits[i * 4 + b] = (v >> (3 - b)) & 1;
    }
}

// Shift the three registers and insert the new bits (last 3 lines of each loop)
void shift_registers(uint8_t t1, uint8_t t2, uint8_t t3)
{
    // (s1..s93)    <- (t3, s1..s92)
    for (int i = 93; i > 1; i--)
        s[i] = s[i - 1];

    s[1] = t3;

    // (s94..s177)  <- (t1, s94..s176)
    for (int i = 177; i > 94; i--)
        s[i] = s[i - 1];

    s[94] = t1;

    // (s178..s288) <- (t2, s178..s287)
    for (int i = 288; i > 178; i--)
        s[i] = s[i - 1];

    s[178] = t2;
}

void key_iv_setup(const uint8_t key[], const uint8_t iv[])
{
    for (int i = 1; i <= 288; i++)
        s[i] = 0;

    for (int i = 0; i < 80; i++)
        s[1 + i] = key[i];  // s1..s80 = K1..K80

    for (int i = 0; i < 80; i++)
        s[94 + i] = iv[i];  // s94..s173 = IV1..IV80

    s[286] = 1;
    s[287] = 1;
    s[288] = 1;  // last three bits = 1

    // In GF(2), "+" is XOR and "." is AND
    for (int i = 1; i <= 4 * 288; i++)
    {
        uint8_t t1 = s[66]  ^ (s[91]  & s[92])  ^ s[93]  ^ s[171];
        uint8_t t2 = s[162] ^ (s[175] & s[176]) ^ s[177] ^ s[264];
        uint8_t t3 = s[243] ^ (s[286] & s[287]) ^ s[288] ^ s[69];

        shift_registers(t1, t2, t3);
    }
}

// Generate N keystream bits into z[0..N-1]
void generate_keystream(uint8_t z[], int N)
{
    for (int i = 0; i < N; i++)
    {
        uint8_t t1 = s[66]  ^ s[93];
        uint8_t t2 = s[162] ^ s[177];
        uint8_t t3 = s[243] ^ s[288];

        z[i] = t1 ^ t2 ^ t3;

        t1 = t1 ^ (s[91]  & s[92])  ^ s[171];
        t2 = t2 ^ (s[175] & s[176]) ^ s[264];
        t3 = t3 ^ (s[286] & s[287]) ^ s[69];

        shift_registers(t1, t2, t3);
    }
}

int main()
{
    const char *key_hex = "FFFFFFFFFFFFFFFFFFFF";
    const char *iv_hex  = "ABABABABABABABABABAB";

    uint8_t key[80], iv[80];

    int N = 80;  // change this to generate a keystream of any length

    hex_to_bits(key_hex, key);
    hex_to_bits(iv_hex, iv);

    key_iv_setup(key, iv);

    uint8_t *z = (uint8_t *)malloc(N);
    generate_keystream(z, N);

    printf("Key = 0x%s\n", key_hex);
    printf("IV  = 0x%s\n", iv_hex);

    printf("\nKeystream (%d bits):\n", N);

    for (int i = 0; i < N; i++)
        printf("%d", z[i]);

    printf("\n");

    // Group every 4 bits into one hex digit (z1 is the leftmost bit)
    printf("\nKeystream (hex): 0x");

    for (int i = 0; i + 3 < N; i += 4)
    {
        int v = (z[i] << 3) | (z[i + 1] << 2) |
                (z[i + 2] << 1) | z[i + 3];

        printf("%X", v);
    }

    printf("\n");

    free(z);

    return 0;
}