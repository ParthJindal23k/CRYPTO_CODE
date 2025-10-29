#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 5

char keyMatrix[SIZE][SIZE];

// Function to check if a character is already in key matrix
int exists(char c, char keyMatrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (keyMatrix[i][j] == c)
                return 1;
    return 0;
}

// Generate key matrix from keyword
void generateKeyMatrix(char key[]) {
    int used[26] = {0};
    int row = 0, col = 0;

    // Convert J -> I
    for (int i = 0; key[i]; i++) {
        if (key[i] == 'J') key[i] = 'I';
    }

    // Insert keyword into matrix
    for (int k = 0; key[k]; k++) {
        char c = toupper(key[k]);
        if (c < 'A' || c > 'Z') continue;
        if (!used[c - 'A']) {
            keyMatrix[row][col++] = c;
            used[c - 'A'] = 1;
            if (col == SIZE) { row++; col = 0; }
        }
    }

    // Fill remaining letters
    for (char c = 'A'; c <= 'Z'; c++) {
        if (c == 'J') continue; // I and J treated same
        if (!used[c - 'A']) {
            keyMatrix[row][col++] = c;
            used[c - 'A'] = 1;
            if (col == SIZE) { row++; col = 0; }
        }
    }
}

// Print key matrix
void printKeyMatrix() {
    printf("Playfair Key Matrix:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", keyMatrix[i][j]);
        }
        printf("\n");
    }
}

// Find position of a character
void findPosition(char c, int *row, int *col) {
    if (c == 'J') c = 'I';
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (keyMatrix[i][j] == c) {
                *row = i;
                *col = j;
                return;
            }
        }
    }
}

// Prepare plaintext (remove spaces, handle doubles, add X if needed)
void prepareText(char text[], char prepared[]) {
    int len = strlen(text);
    int k = 0;
    for (int i = 0; i < len; i++) {
        char c = toupper(text[i]);
        if (c < 'A' || c > 'Z') continue;
        if (c == 'J') c = 'I';

        if (k > 0 && prepared[k-1] == c) {
            prepared[k++] = 'X'; // insert X between double letters
        }
        prepared[k++] = c;
    }
    if (k % 2 != 0) prepared[k++] = 'X'; // make length even
    prepared[k] = '\0';
}

// Encrypt a digraph
void encryptPair(char a, char b, char *c1, char *c2) {
    int r1, c1pos, r2, c2pos;
    findPosition(a, &r1, &c1pos);
    findPosition(b, &r2, &c2pos);

    if (r1 == r2) { // Same row
        *c1 = keyMatrix[r1][(c1pos + 1) % SIZE];
        *c2 = keyMatrix[r2][(c2pos + 1) % SIZE];
    } else if (c1pos == c2pos) { // Same column
        *c1 = keyMatrix[(r1 + 1) % SIZE][c1pos];
        *c2 = keyMatrix[(r2 + 1) % SIZE][c2pos];
    } else { // Rectangle
        *c1 = keyMatrix[r1][c2pos];
        *c2 = keyMatrix[r2][c1pos];
    }
}

// Decrypt a digraph
void decryptPair(char a, char b, char *p1, char *p2) {
    int r1, c1pos, r2, c2pos;
    findPosition(a, &r1, &c1pos);
    findPosition(b, &r2, &c2pos);

    if (r1 == r2) { // Same row
        *p1 = keyMatrix[r1][(c1pos + SIZE - 1) % SIZE];
        *p2 = keyMatrix[r2][(c2pos + SIZE - 1) % SIZE];
    } else if (c1pos == c2pos) { // Same column
        *p1 = keyMatrix[(r1 + SIZE - 1) % SIZE][c1pos];
        *p2 = keyMatrix[(r2 + SIZE - 1) % SIZE][c2pos];
    } else { // Rectangle
        *p1 = keyMatrix[r1][c2pos];
        *p2 = keyMatrix[r2][c1pos];
    }
}

int main() {
    char key[] = "MIDSEM";     // Example keyword
    char plaintext[] = "VADODARA"; // Example plaintext

    generateKeyMatrix(key);
    printKeyMatrix();

    char prepared[100];
    prepareText(plaintext, prepared);

    printf("\nPrepared Plaintext: %s\n", prepared);

    // Encrypt
    char ciphertext[100];
    int k = 0;
    for (int i = 0; prepared[i]; i += 2) {
        char c1, c2;
        encryptPair(prepared[i], prepared[i+1], &c1, &c2);
        ciphertext[k++] = c1;
        ciphertext[k++] = c2;
    }
    ciphertext[k] = '\0';
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt back
    char decrypted[100];
    k = 0;
    for (int i = 0; ciphertext[i]; i += 2) {
        char p1, p2;
        decryptPair(ciphertext[i], ciphertext[i+1], &p1, &p2);
        decrypted[k++] = p1;
        decrypted[k++] = p2;
    }
    decrypted[k] = '\0';
    printf("Decrypted Text: %s\n", decrypted);

    return 0;
}
