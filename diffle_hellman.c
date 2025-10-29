#include <stdio.h>



long long modexp(long long a, long long g, long long p) {
    long long out = 1;
    a = a % p;
    while (g > 0) {
        if (g % 2 == 1) {
            out = (out * a) % p;
        }
        g = g >> 1;
        a = (a * a) % p;
    }
    return out;
}

int main() {
    


    long long p =  181; 
    long long g = 2;  

    // Alice and Bob pick private keys
    long long a = 97;
    long long b = 82;

    // Compute public keys
    long long A = modexp(g, a, p);
    long long B = modexp(g, b, p);

    // Each computes the shared secret
    long long secretA = modexp(B, a, p);
    long long secretB = modexp(A, b, p);

    printf("Public prime p = %lld, generator g = %lld\n", p, g);
    printf("Alice private = %lld, public = %lld\n", a, A);
    printf("Bob   private = %lld, public = %lld\n", b, B);

    printf("Alice shared secret = %lld\n", secretA);
    printf("Bob   shared secret = %lld\n", secretB);

    if (secretA == secretB) {
        printf("Success: Shared secret matches!\n");
    } else {
        printf("Error: Shared secrets differ!\n");
    }

    return 0;
}