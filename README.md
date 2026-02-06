# Safe Salesforce Passwords

## Problem Description

Calculate the number of safe passwords that satisfy:
1. Length is exactly `n`
2. Contains only lowercase English characters (a-z)
3. Does NOT contain `k` or more consecutive identical characters

Return the result modulo 10^9 + 7.

## Solution Approach

### Dynamic Programming

The solution uses dynamic programming where:
- `dp[i][j]` = number of valid passwords of length `i` ending with exactly `j` consecutive identical characters
- `j` ranges from 1 to `k-1` (since `k` or more is invalid)

### Algorithm

1. **Base Case**: `dp[1][1] = 26` (any single character from a-z)

2. **Transition**: For each state `dp[i][j]`:
   - **Add same character**: If `j+1 < k`, we can extend with the same character
     - `dp[i+1][j+1] += dp[i][j]`
   - **Add different character**: We can always switch to a different character (25 choices)
     - `dp[i+1][1] += dp[i][j] * 25`

3. **Result**: Sum all `dp[n][j]` for `j` from 1 to `k-1`

### Time Complexity
- O(n * k) - we fill an n×k table with constant operations per cell

### Space Complexity
- O(n * k) - for the DP table

## Test Cases

| n | k | Output | Explanation |
|---|---|--------|-------------|
| 2 | 2 | 650 | 26² - 26 = 676 - 26 = 650 |
| 3 | 3 | 17550 | 26³ - 26 = 17576 - 26 = 17550 |
| 3 | 2 | 16250 | 26³ - (passwords with 2+ consecutive chars) |

## Usage

```bash
# Compile
gcc -o solution solution.c -Wall

# Run with input
echo "3 3" | ./solution
# Output: 17550
```

## Implementation Details

- Uses modulo arithmetic throughout to prevent overflow
- Memory is dynamically allocated and properly freed
- Handles large inputs up to n = 10^5 efficiently
