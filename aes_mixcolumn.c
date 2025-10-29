#include <stdio.h>
#include <stdint.h>

// xtime: multiply by 2 in GF(2^8) with AES reduction polynomial (0x1B)
uint8_t xtime(uint8_t x) {
    return (x << 1) ^ ((x & 0x80) ? 0x1B : 0x00);
}

// multiply in GF(2^8)
uint8_t gmul(uint8_t a, uint8_t b) {
    uint8_t p = 0;
    while (b) {
        if (b & 1)
            p ^= a;
        a = xtime(a);
        b >>= 1;
    }
    return p;
}

// Perform AES MixColumn on one column (4 bytes)
void mixColumn(uint8_t *col) {
    uint8_t a0 = col[0];
    uint8_t a1 = col[1];
    uint8_t a2 = col[2];
    uint8_t a3 = col[3];

    // According to AES MixColumns matrix
    col[0] = gmul(2, a0) ^ gmul(3, a1) ^ a2 ^ a3;
    col[1] = a0 ^ gmul(2, a1) ^ gmul(3, a2) ^ a3;
    col[2] = a0 ^ a1 ^ gmul(2, a2) ^ gmul(3, a3);
    col[3] = gmul(3, a0) ^ a1 ^ a2 ^ gmul(2, a3);
}

int main() {
    // Example input: (23, 67, 45, 89)
    uint8_t col[4] = {160,189,63,98};

    mixColumn(col);

    printf("After MixColumn: (x,y,z,w) = (%d, %d, %d, %d)\n",
           col[0], col[1], col[2], col[3]);

    return 0;
}
