// Lab 6 - Exercise 5: Demonstrating keystream reuse
// Two messages encrypted with the SAME seed (same keystream)
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_LEN 64

const uint64_t M = 2147483647ULL;
const uint64_t A = 48271ULL;

void make_keystream(uint64_t seed, uint8_t keystream[], int len)
{
    uint64_t x = seed;

    for (int i = 0; i < len; i++)
    {
        x = (A * x) % M;
        keystream[i] = (uint8_t)(x % 256);
    }
}

int text_length(const char *s)
{
    int len = 0;

    while (s[len] != '\0')
        len++;

    return len;
}

void print_hex(const char *label, const uint8_t data[], int len)
{
    printf("%s", label);

    for (int i = 0; i < len; i++)
        printf("%02X ", data[i]);

    printf("\n");
}

int main()
{
    const char *p1 = "ATTACK AT DAWN";
    const char *p2 = "MEET AT NOON";

    uint64_t seed = 12345;  // same seed for both messages = keystream reuse

    int len1 = text_length(p1);
    int len2 = text_length(p2);

    int len = (len1 < len2) ? len1 : len2;  // XOR only where both have data

    uint8_t ks[MAX_LEN], c1[MAX_LEN], c2[MAX_LEN];
    uint8_t c1_xor_c2[MAX_LEN], p1_xor_p2[MAX_LEN];

    make_keystream(seed, ks, len1);  // len1 is the longer message

    for (int i = 0; i < len1; i++)
        c1[i] = (uint8_t)p1[i] ^ ks[i];

    for (int i = 0; i < len2; i++)
        c2[i] = (uint8_t)p2[i] ^ ks[i];

    printf("P1 = \"%s\"\n", p1);
    printf("P2 = \"%s\"\n\n", p2);

    print_hex("Keystream : ", ks, len1);
    print_hex("C1        : ", c1, len1);
    print_hex("C2        : ", c2, len2);

    // Compute C1 XOR C2 and P1 XOR P2
    for (int i = 0; i < len; i++)
    {
        c1_xor_c2[i] = c1[i] ^ c2[i];
        p1_xor_p2[i] = (uint8_t)p1[i] ^ (uint8_t)p2[i];
    }

    printf("\n");

    print_hex("C1 XOR C2 : ", c1_xor_c2, len);
    print_hex("P1 XOR P2 : ", p1_xor_p2, len);

    int same = 1;

    for (int i = 0; i < len; i++)
        if (c1_xor_c2[i] != p1_xor_p2[i])
            same = 0;

    printf("C1 XOR C2 == P1 XOR P2 ? %s\n",
           same ? "YES - the keystream cancelled out" : "NO");

    // Attack: if the attacker knows or guesses P2, they recover P1
    // without ever knowing the seed or keystream.
    printf("\nAttacker knows P2 and computes C1 XOR C2 XOR P2:\n");
    printf("Recovered P1: ");

    for (int i = 0; i < len; i++)
        printf("%c", c1_xor_c2[i] ^ (uint8_t)p2[i]);

    printf("\n");

    return 0;
}