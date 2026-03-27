#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct node {
    int number;
    bool isPrime = 0;
    node* previousPrime = NULL;
};

class primes {
public:
    node* allPrimes = new node[256];
    int answerArray[128];

    primes() {
        for (int i = 0; i < 128; i++) {
            answerArray[i] = NULL;
        }
        fillPrimeArray();
    }

    void fillPrimeArray() {
        for (int i = 1; i < 256; i++) {
            allPrimes[i - 1].number = i;
            if (isPrime(i)) {
                allPrimes[i - 1].isPrime = 1;
                allPrimes[i].previousPrime = &allPrimes[i - 1];
            } else {
                allPrimes[i - 1].isPrime = 0;
                allPrimes[i].previousPrime = allPrimes[i - 1].previousPrime;
            }
        }
    }

    int smallerPrime(int n) const {
        if (n <= 2) return -1;
        return allPrimes[n - 1].previousPrime->number;
    }

    void setFirstEntry(int n) {
        answerArray[0] = n;
    }

    static bool isPrime(int n) {
        if (n % 2 == 0 && n != 2) return false;
        if (n < 2) return false;
        if (n == 2) return true;
        for (int i = 3; i * i <= n; i += 2) {
            if (n % i == 0) return false;
        }
        return true;
    }

    // Function that prints the array content up to a given index
    void printArray(int consideredArrayLength) {
        for (int i = 0; i < consideredArrayLength - 1; i++) {
            printf("%d+", answerArray[i]);
        }
        printf("%d\n", answerArray[consideredArrayLength - 1]);
    }

    // Function that fills all array indices in a given range with a specific value
    void fillArray(int pastArrayLength, int currentArraylength, int filler) {
        for (int i = pastArrayLength; i < currentArraylength; i++) {
            answerArray[i] = filler;
        }
    }

    void alg(int number, int prime, int consideredArrayLength) {
        // If "number" reached 0, it means valid numbers meeting the criteria were found
        if (number == 0) {
            // Print the results
            printArray(consideredArrayLength);
            // End recursion
            return;
        }

        // If "number" reached 1, it means valid numbers could not be found
        if (number == 1) {
            return;
        }

        // If "prime" is -1, all prime numbers have already been checked
        if (prime == -1) {
            return;
        }

        // Check how many times the prime number fits into the given number
        int k = number / prime;
        for (int i = 0; i <= k; i++) {
            // Recursively try all possible combinations of prime numbers
            fillArray(consideredArrayLength, consideredArrayLength + i, prime);
            alg(number - i * prime, smallerPrime(prime), consideredArrayLength + i);
        }
    }
};

int main() {
    primes primes;
    int numberOfLines = 0, n = 0, k = 0;
    scanf("%d", &numberOfLines);
    while (numberOfLines) {
        scanf("%d %d", &n, &k);
        if (primes.isPrime(k)) {
            primes.setFirstEntry(k);
            // Start the algorithm with the number reduced by the given prime;
            // it's already in the array because it must be part of the answer
            primes.alg(n - k, k, 1);
        }
        numberOfLines--;
    }
}