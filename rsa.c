#include <stdio.h>
#include <math.h>

// Function to compute GCD
long long gcd(long long a, long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to compute modular inverse (for finding d)
long long modInverse(long long e, long long phi) {
    long long t1 = 0, t2 = 1, r1 = phi, r2 = e;
    long long q, t, r;
    while (r2 > 0) {
        q = r1 / r2;
        r = r1 - q * r2;
        r1 = r2;
        r2 = r;
        t = t1 - q * t2;
        t1 = t2;
        t2 = t;
    }
    if (t1 < 0)
        t1 = t1 + phi;
    return t1;
}

// Function for modular exponentiation (for encryption/decryption)
long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp / 2;
        base = (base * base) % mod;
    }
    return result;
}

int main() {
    long long p = 53, q = 73;
    long long n = p * q;
    long long phi = (p - 1) * (q - 1);
    long long e = 679;
    long long M = 1234;

    // Find d (modular inverse)
    long long d = modInverse(e, phi);

    // Encrypt message
    long long C = modExp(M, e, n);

    // Decrypt message
    long long decrypted = modExp(C, d, n);

    printf("p = %lld, q = %lld\n", p, q);
    printf("n = %lld\n", n);
    printf("phi(n) = %lld\n", phi);
    printf("Public Key (e, n) = (%lld, %lld)\n", e, n);
    printf("Decryption Key d = %lld\n", d);
    printf("Ciphertext C = %lld\n", C);
    printf("Decrypted Message = %lld\n", decrypted);

    return 0;
}
