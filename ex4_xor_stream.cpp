// Lab 6 - Exercise 4: Simple XOR Stream Cipher using the LCG keystream
// Only uses the allowed headers (no <string.h>)
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_LEN 256

const uint64_t M = 2147483647ULL;
const uint64_t A = 48271ULL;

// Fill keystream[] with len bytes from the LCG (value % 256)
void make_keystream(uint64_t seed, uint8_t keystream[], int len)
{
    uint64_t x = seed;

    for (int i = 0; i < len; i++)
    {
        x = (A * x) % M;
        keystream[i] = (uint8_t)(x % 256);
    }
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
    char input[MAX_LEN];

    uint8_t plaintext[MAX_LEN] = {0}, keystream[MAX_LEN] = {0};
    uint8_t ciphertext[MAX_LEN] = {0}, decrypted[MAX_LEN] = {0};

    uint64_t seed = 12345;

    // 1. Read plaintext from the user
    printf("Enter plaintext: ");

    if (fgets(input, MAX_LEN, stdin) == NULL)
        return 1;

    // Find the length ourselves and drop the newline from fgets
    int len = 0;

    while (input[len] != '\0' && input[len] != '\n')
    {
        plaintext[len] = (uint8_t)input[len];
        len++;
    }

    // 2 + 3. Generate the keystream from the LCG, one byte per character
    make_keystream(seed, keystream, len);

    // 4. XOR plaintext with keystream
    for (int i = 0; i < len; i++)
        ciphertext[i] = plaintext[i] ^ keystream[i];

    // 5. Print everything in hex
    print_hex("Plaintext : ", plaintext, len);
    print_hex("Keystream : ", keystream, len);
    print_hex("Ciphertext: ", ciphertext, len);

    // Extra: decrypt with the same keystream to show it works both ways
    for (int i = 0; i < len; i++)
        decrypted[i] = ciphertext[i] ^ keystream[i];

    printf("Decrypted : ");

    for (int i = 0; i < len; i++)
        printf("%c", decrypted[i]);

    printf("\n");

    return 0;
}