#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 1000000007
#define ALPHABET_SIZE 26

/*
 * Complete the 'countValidPasswords' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n - the length of the password
 *  2. INTEGER k - the number of matching consecutive characters should be less than this number
 */

int countValidPasswords(int n, int k) {
    // dp[i][j] represents the number of valid passwords of length i
    // where the last j characters are identical
    // j ranges from 1 to k-1 (since k or more consecutive is invalid)
    
    long long** dp = (long long**)malloc((n + 1) * sizeof(long long*));
    for (int i = 0; i <= n; i++) {
        dp[i] = (long long*)calloc(k, sizeof(long long));
    }
    
    // Base case: passwords of length 1 with 1 identical character at the end
    dp[1][1] = ALPHABET_SIZE;
    
    // Fill the DP table
    for (int i = 1; i < n; i++) {
        for (int j = 1; j < k; j++) {
            if (dp[i][j] == 0) continue;
            
            // Option 1: Add the same character (if j+1 < k)
            if (j + 1 < k) {
                dp[i + 1][j + 1] = (dp[i + 1][j + 1] + dp[i][j]) % MOD;
            }
            
            // Option 2: Add a different character (25 choices)
            dp[i + 1][1] = (dp[i + 1][1] + (dp[i][j] * (ALPHABET_SIZE - 1)) % MOD) % MOD;
        }
    }
    
    // Sum up all valid passwords of length n
    long long result = 0;
    for (int j = 1; j < k; j++) {
        result = (result + dp[n][j]) % MOD;
    }
    
    // Free allocated memory
    for (int i = 0; i <= n; i++) {
        free(dp[i]);
    }
    free(dp);
    
    return (int)result;
}

int main() {
    int n, k;
    
    // Read input
    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Error reading n\n");
        return 1;
    }
    if (scanf("%d", &k) != 1) {
        fprintf(stderr, "Error reading k\n");
        return 1;
    }
    
    // Calculate and print result
    int result = countValidPasswords(n, k);
    printf("%d\n", result);
    
    return 0;
}
