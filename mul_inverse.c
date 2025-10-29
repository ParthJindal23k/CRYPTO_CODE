#include <stdio.h>
#include <stdint.h>

// xtime: multiply by 2 in GF(2^8)
uint8_t xtime(uint8_t x) {
    return (x << 1) ^ ((x & 0x80) ? 0x1B : 0x00);
}

// multiply in GF(2^8) with AES polynomial (0x11B)
uint8_t gmul(uint8_t a, uint8_t b) {
    uint8_t p = 0;
    for (int i = 0; i < 8; i++) {
        if (b & 1) p ^= a;
        uint8_t hi_bit = a & 0x80;
        a <<= 1;
        if (hi_bit) a ^= 0x1B;  // reduction by AES poly
        b >>= 1;
    }
    return p;
}

// Compute multiplicative inverse in GF(2^8) by brute force
uint8_t multiplicative_inverse(uint8_t a) {
    if (a == 0) return 0; // 0 has no inverse

    for (uint16_t x = 1; x < 256; x++) {
        if (gmul(a, (uint8_t)x) == 1)
            return (uint8_t)x;
    }
    return 0; // should never happen
}

int main() {
    uint8_t g = 0xD3;  // Our input value D3 (211 in decimal)

    uint8_t inv = multiplicative_inverse(g);

    printf("Inverse of %d (0x%02X) in GF(2^8) is %d (0x%02X)\n", g, g, inv, inv);

    // Verification
    printf("Check: 0x%02X * 0x%02X mod 0x11B = 0x%02X\n", g, inv, gmul(g, inv));

    return 0;
}
