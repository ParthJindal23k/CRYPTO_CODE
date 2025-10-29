#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MOD 26

// Affine encryption: C = (a*P + b) mod 26
char affineEncryptChar(char p, int a, int b) {
    if (!isalpha(p)) return p; // ignore non-letters
    p = toupper(p);
    int P = p - 'A';
    int C = (a * P + b) % MOD;
    return (char)(C + 'A');
}

// Encrypt a string with Affine cipher
void affineEncrypt(char plaintext[], char ciphertext[], int a, int b) {
    int len = strlen(plaintext);
    for (int i = 0; i < len; i++) {
        ciphertext[i] = affineEncryptChar(plaintext[i], a, b);
    }
    ciphertext[len] = '\0';
}

int main() {
    char plaintext[] = "MIDSEM";
    char ciphertext[100];
    int a = 11, b = 16; // Key (11,16)

    affineEncrypt(plaintext, ciphertext, a, b);

    printf("Plaintext : %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}
