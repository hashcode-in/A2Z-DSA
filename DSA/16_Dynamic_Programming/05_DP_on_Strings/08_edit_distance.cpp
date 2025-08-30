/*
Problem: Edit Distance (DP-33)
Link: https://takeuforward.org/data-structure/edit-distance-dp-33/

Problem Statement:
Given two strings word1 and word2, return the minimum number of operations required to convert word1 to word2.
You have the following three operations permitted on a word:
1. Insert a character
2. Delete a character
3. Replace a character

Example 1:
Input: word1 = "horse", word2 = "ros"
Output: 3
Explanation: 
horse -> rorse (replace 'h' with 'r')
rorse -> rose (remove 'r')
rose -> ros (remove 'e')

Example 2:
Input: word1 = "intention", word2 = "execution"
Output: 5
Explanation: 
intention -> inention (remove 't')
inention -> enention (replace 'i' with 'e')
enention -> exention (replace 'n' with 'x')
exention -> exection (replace 'n' with 'c')
exection -> execution (insert 'u')

CONCEPT & APPROACH:
This is the classic Edit Distance problem, also known as Levenshtein Distance.
The key insight is to use dynamic programming where dp[i][j] represents the minimum
operations to convert word1[0...i-1] to word2[0...j-1].

Recurrence Relations:
- If word1[i-1] == word2[j-1]: dp[i][j] = dp[i-1][j-1] (no operation needed)
- Else: dp[i][j] = 1 + min(
    dp[i-1][j],     // Delete from word1
    dp[i][j-1],     // Insert to word1
    dp[i-1][j-1]    // Replace in word1
  )

Base cases:
- dp[i][0] = i (delete all i characters from word1)
- dp[0][j] = j (insert all j characters to make word2)

Time Complexity: O(m*n) where m = len(word1), n = len(word2)
Space Complexity: O(m*n) for 2D DP, can be optimized to O(min(m,n))
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: 2D DP (Tabulation)
    // Time: O(m*n), Space: O(m*n)
    int minDistanceTabulation(string word1, string word2) {
        int m = word1.length(), n = word2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Base cases
        for (int i = 0; i <= m; i++) {
            dp[i][0] = i; // Delete all characters from word1
        }
        for (int j = 0; j <= n; j++) {
            dp[0][j] = j; // Insert all characters to make word2
        }
        
        // Fill the DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    // Characters match, no operation needed
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    // Take minimum of three operations
                    dp[i][j] = 1 + min({
                        dp[i - 1][j],     // Delete
                        dp[i][j - 1],     // Insert
                        dp[i - 1][j - 1]  // Replace
                    });
                }
            }
        }
        
        return dp[m][n];
    }
    
    // Approach 2: Space Optimized DP (Two Arrays)
    // Time: O(m*n), Space: O(n)
    int minDistanceOptimized(string word1, string word2) {
        int m = word1.length(), n = word2.length();
        
        // Make word2 the shorter string for space optimization
        if (m < n) {
            swap(word1, word2);
            swap(m, n);
        }
        
        vector<int> prev(n + 1), curr(n + 1);
        
        // Initialize base case
        for (int j = 0; j <= n; j++) {
            prev[j] = j;
        }
        
        for (int i = 1; i <= m; i++) {
            curr[0] = i; // Base case for current row
            
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    curr[j] = prev[j - 1];
                } else {
                    curr[j] = 1 + min({
                        prev[j],      // Delete
                        curr[j - 1],  // Insert
                        prev[j - 1]   // Replace
                    });
                }
            }
            
            prev = curr;
        }
        
        return prev[n];
    }
    
    // Approach 3: Recursive with Memoization
    // Time: O(m*n), Space: O(m*n)
    int minDistanceMemo(string word1, string word2) {
        int m = word1.length(), n = word2.length();
        vector<vector<int>> memo(m, vector<int>(n, -1));
        return solveMemo(word1, word2, m - 1, n - 1, memo);
    }
    
private:
    int solveMemo(string& word1, string& word2, int i, int j, vector<vector<int>>& memo) {
        // Base cases
        if (i < 0) return j + 1; // Insert all remaining characters of word2
        if (j < 0) return i + 1; // Delete all remaining characters of word1
        
        if (memo[i][j] != -1) return memo[i][j];
        
        if (word1[i] == word2[j]) {
            memo[i][j] = solveMemo(word1, word2, i - 1, j - 1, memo);
        } else {
            int deleteOp = 1 + solveMemo(word1, word2, i - 1, j, memo);
            int insertOp = 1 + solveMemo(word1, word2, i, j - 1, memo);
            int replaceOp = 1 + solveMemo(word1, word2, i - 1, j - 1, memo);
            
            memo[i][j] = min({deleteOp, insertOp, replaceOp});
        }
        
        return memo[i][j];
    }

public:
    // Approach 4: Recursive (Brute Force) - for understanding
    // Time: O(3^max(m,n)), Space: O(max(m,n))
    int minDistanceRecursive(string word1, string word2) {
        return solveRecursive(word1, word2, word1.length() - 1, word2.length() - 1);
    }
    
private:
    int solveRecursive(string& word1, string& word2, int i, int j) {
        // Base cases
        if (i < 0) return j + 1;
        if (j < 0) return i + 1;
        
        if (word1[i] == word2[j]) {
            return solveRecursive(word1, word2, i - 1, j - 1);
        } else {
            int deleteOp = 1 + solveRecursive(word1, word2, i - 1, j);
            int insertOp = 1 + solveRecursive(word1, word2, i, j - 1);
            int replaceOp = 1 + solveRecursive(word1, word2, i - 1, j - 1);
            
            return min({deleteOp, insertOp, replaceOp});
        }
    }

public:
    // Approach 5: Print the sequence of operations
    // Time: O(m*n), Space: O(m*n)
    vector<string> printEditOperations(string word1, string word2) {
        int m = word1.length(), n = word2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Fill base cases
        for (int i = 0; i <= m; i++) dp[i][0] = i;
        for (int j = 0; j <= n; j++) dp[0][j] = j;
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                }
            }
        }
        
        // Reconstruct operations
        vector<string> operations;
        int i = m, j = n;
        
        while (i > 0 || j > 0) {
            if (i > 0 && j > 0 && word1[i - 1] == word2[j - 1]) {
                // Characters match, no operation
                i--;
                j--;
            } else if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + 1) {
                // Replace operation
                operations.push_back("Replace '" + string(1, word1[i - 1]) + 
                                   "' with '" + string(1, word2[j - 1]) + "' at position " + to_string(i - 1));
                i--;
                j--;
            } else if (i > 0 && dp[i][j] == dp[i - 1][j] + 1) {
                // Delete operation
                operations.push_back("Delete '" + string(1, word1[i - 1]) + "' at position " + to_string(i - 1));
                i--;
            } else if (j > 0 && dp[i][j] == dp[i][j - 1] + 1) {
                // Insert operation
                operations.push_back("Insert '" + string(1, word2[j - 1]) + "' at position " + to_string(i));
                j--;
            }
        }
        
        reverse(operations.begin(), operations.end());
        return operations;
    }
    
    // Approach 6: Edit distance with different operation costs
    // Time: O(m*n), Space: O(m*n)
    int minDistanceWithCosts(string word1, string word2, int insertCost, int deleteCost, int replaceCost) {
        int m = word1.length(), n = word2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Base cases with costs
        for (int i = 0; i <= m; i++) {
            dp[i][0] = i * deleteCost;
        }
        for (int j = 0; j <= n; j++) {
            dp[0][j] = j * insertCost;
        }
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = min({
                        dp[i - 1][j] + deleteCost,      // Delete
                        dp[i][j - 1] + insertCost,      // Insert
                        dp[i - 1][j - 1] + replaceCost  // Replace
                    });
                }
            }
        }
        
        return dp[m][n];
    }
    
    // Approach 7: Edit distance allowing only specific operations
    // Time: O(m*n), Space: O(m*n)
    int minDistanceRestrictedOps(string word1, string word2, bool allowInsert, bool allowDelete, bool allowReplace) {
        int m = word1.length(), n = word2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, INT_MAX));
        
        // Base cases
        if (allowDelete) {
            for (int i = 0; i <= m; i++) {
                dp[i][0] = i;
            }
        } else {
            dp[0][0] = 0;
        }
        
        if (allowInsert) {
            for (int j = 0; j <= n; j++) {
                dp[0][j] = j;
            }
        } else {
            dp[0][0] = 0;
        }
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    vector<int> options;
                    
                    if (allowDelete && dp[i - 1][j] != INT_MAX) {
                        options.push_back(dp[i - 1][j] + 1);
                    }
                    if (allowInsert && dp[i][j - 1] != INT_MAX) {
                        options.push_back(dp[i][j - 1] + 1);
                    }
                    if (allowReplace && dp[i - 1][j - 1] != INT_MAX) {
                        options.push_back(dp[i - 1][j - 1] + 1);
                    }
                    
                    if (!options.empty()) {
                        dp[i][j] = *min_element(options.begin(), options.end());
                    }
                }
            }
        }
        
        return dp[m][n] == INT_MAX ? -1 : dp[m][n];
    }
    
    // Approach 8: Case insensitive edit distance
    // Time: O(m*n), Space: O(min(m,n))
    int minDistanceCaseInsensitive(string word1, string word2) {
        // Convert to lowercase
        transform(word1.begin(), word1.end(), word1.begin(), ::tolower);
        transform(word2.begin(), word2.end(), word2.begin(), ::tolower);
        
        return minDistanceOptimized(word1, word2);
    }
};

// Test function
void testEditDistance() {
    Solution sol;
    
    // Test cases
    vector<pair<string, string>> testCases = {
        {"horse", "ros"},          // Expected: 3
        {"intention", "execution"}, // Expected: 5
        {"", ""},                  // Expected: 0
        {"abc", ""},               // Expected: 3
        {"", "abc"},               // Expected: 3
        {"abc", "abc"},            // Expected: 0
        {"abc", "def"},            // Expected: 3
        {"kitten", "sitting"},     // Expected: 3
        {"saturday", "sunday"},    // Expected: 3
        {"exponential", "polynomial"}, // Expected: 6
        {"distance", "editing"},   // Expected: 5
        {"algorithm", "altruistic"} // Expected: 6
    };
    
    cout << "=== Edit Distance Test Cases ===\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string word1 = testCases[i].first;
        string word2 = testCases[i].second;
        
        cout << "Test Case " << (i + 1) << ": \"" << word1 << "\" -> \"" << word2 << "\"\n";
        
        // Test all approaches
        int result1 = sol.minDistanceTabulation(word1, word2);
        int result2 = sol.minDistanceOptimized(word1, word2);
        int result3 = sol.minDistanceMemo(word1, word2);
        
        cout << "2D DP: " << result1 << "\n";
        cout << "Space Optimized: " << result2 << "\n";
        cout << "Memoization: " << result3 << "\n";
        
        // Print operations sequence
        auto operations = sol.printEditOperations(word1, word2);
        cout << "Operations sequence:\n";
        for (const string& op : operations) {
            cout << "  " << op << "\n";
        }
        
        // Test with different costs
        int costResult = sol.minDistanceWithCosts(word1, word2, 2, 3, 1);
        cout << "With costs (ins=2, del=3, rep=1): " << costResult << "\n";
        
        // Test restricted operations
        int restrictedResult = sol.minDistanceRestrictedOps(word1, word2, true, true, false);
        cout << "Without replace operation: " << restrictedResult << "\n";
        
        // Test case insensitive
        int caseInsensitive = sol.minDistanceCaseInsensitive(word1, word2);
        cout << "Case insensitive: " << caseInsensitive << "\n";
        
        cout << "---\n";
    }
}

int main() {
    testEditDistance();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. 2D DP (Tabulation):
   - Time: O(m*n) - fill m*n table
   - Space: O(m*n) - DP table
   - Most intuitive and commonly used

2. Space Optimized:
   - Time: O(m*n) - same computation
   - Space: O(min(m,n)) - only need previous row
   - Best space complexity

3. Memoization:
   - Time: O(m*n) - each state computed once
   - Space: O(m*n) - memo table + recursion stack
   - Top-down approach

4. Recursive (Brute Force):
   - Time: O(3^max(m,n)) - three choices at each step
   - Space: O(max(m,n)) - recursion stack
   - Only for understanding, not practical

INTERVIEW INSIGHTS:
1. Start with the three operations explanation
2. Draw the recurrence relation clearly
3. Explain base cases (empty strings)
4. Show how to trace back operations
5. Discuss space optimization techniques
6. Handle edge cases (empty strings, identical strings)
7. Mention variations (different costs, restricted operations)

KEY PATTERNS:
- Classic DP problem with multiple choices
- String transformation problems
- Space optimization using rolling arrays
- Operation reconstruction techniques
- Cost-based variations

FOLLOW-UP QUESTIONS:
1. What if operations have different costs?
2. What if only certain operations are allowed?
3. How to find the actual sequence of operations?
4. What if we want case-insensitive comparison?
5. How to handle very large strings efficiently?
6. What if we want to minimize specific types of operations?

EDGE CASES:
- Empty strings (one or both)
- Identical strings (result = 0)
- Completely different strings
- Single character strings
- Very long strings (space optimization important)

RELATED PROBLEMS:
- Minimum Insertions/Deletions (DP-30) - subset of edit distance
- Longest Common Subsequence (DP-26) - related concept
- String matching problems
- Sequence alignment in bioinformatics

COMMON MISTAKES:
1. Wrong indexing in string comparison
2. Incorrect base case initialization
3. Not considering all three operations
4. Wrong order in min() function
5. Space optimization direction errors

OPTIMIZATION TECHNIQUES:
1. Space optimization using two arrays
2. Making shorter string the column dimension
3. Early termination for identical strings
4. Character frequency pre-check for impossible cases
*/
