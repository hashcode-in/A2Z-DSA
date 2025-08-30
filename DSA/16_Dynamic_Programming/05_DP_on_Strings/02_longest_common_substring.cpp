/*
    Problem: Longest Common Substring (DP-27)
    
    Problem Statement:
    Given two strings, find the length of the longest common substring.
    A substring is a contiguous sequence of characters within a string.
    
    Example 1:
    Input: s1 = "GeeksforGeeks", s2 = "GeeksQuiz"
    Output: 5
    Explanation: The longest common substring is "Geeks" and its length is 5.
    
    Example 2:
    Input: s1 = "abcdxyz", s2 = "xyzabcd"
    Output: 4
    Explanation: The longest common substring is "abcd" and its length is 4.
    
    Example 3:
    Input: s1 = "zxabcdezy", s2 = "yzabcdezx"
    Output: 6
    Explanation: The longest common substring is "abcdez" and its length is 6.
    
    CONCEPT & APPROACH:
    Unlike LCS (subsequence), this problem requires CONTIGUOUS characters.
    Key insight: If characters match, extend the current substring length.
    If they don't match, reset the current substring length to 0.
    
    Difference from LCS:
    - LCS: Characters can be non-contiguous (subsequence)
    - LCS: dp[i][j] = max(dp[i-1][j], dp[i][j-1]) when chars don't match
    - Substring: Characters must be contiguous
    - Substring: dp[i][j] = 0 when chars don't match
    
    Recurrence Relation:
    dp[i][j] = dp[i-1][j-1] + 1 if s1[i-1] == s2[j-1]
             = 0 otherwise
    
    Base Case:
    dp[0][j] = 0 and dp[i][0] = 0 (empty string has no common substring)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(2^(m+n)) - exponential
    // Space Complexity: O(m+n) - recursion stack depth
    int longestCommonSubstringRecursive(string s1, string s2) {
        int maxLen = 0;
        lcsRecursiveHelper(s1, s2, s1.length(), s2.length(), 0, maxLen);
        return maxLen;
    }
    
private:
    void lcsRecursiveHelper(string& s1, string& s2, int i, int j, int currentLen, int& maxLen) {
        // Update maximum length found so far
        maxLen = max(maxLen, currentLen);
        
        // Base case: if either string is exhausted
        if (i == 0 || j == 0) {
            return;
        }
        
        // If characters match, extend current substring
        if (s1[i-1] == s2[j-1]) {
            lcsRecursiveHelper(s1, s2, i-1, j-1, currentLen + 1, maxLen);
        }
        
        // Try all possible starting positions (this makes it exponential)
        lcsRecursiveHelper(s1, s2, i-1, j, 0, maxLen);
        lcsRecursiveHelper(s1, s2, i, j-1, 0, maxLen);
    }
    
public:
    // Approach 2: 2D Tabulation (Bottom-Up DP) - Most Common
    // Time Complexity: O(m*n)
    // Space Complexity: O(m*n)
    int longestCommonSubstring(string s1, string s2) {
        int m = s1.length(), n = s2.length();
        
        // dp[i][j] = length of common substring ending at s1[i-1] and s2[j-1]
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        int maxLength = 0;
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i-1] == s2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                    maxLength = max(maxLength, dp[i][j]);
                } else {
                    dp[i][j] = 0; // Reset for substring (key difference from LCS)
                }
            }
        }
        
        return maxLength;
    }
    
    // Approach 3: Space Optimized 1D DP
    // Time Complexity: O(m*n)
    // Space Complexity: O(min(m,n))
    int longestCommonSubstringSpaceOptimized(string s1, string s2) {
        // Make s1 the shorter string for space optimization
        if (s1.length() > s2.length()) {
            swap(s1, s2);
        }
        
        int m = s1.length(), n = s2.length();
        vector<int> prev(m + 1, 0), curr(m + 1, 0);
        int maxLength = 0;
        
        for (int j = 1; j <= n; j++) {
            for (int i = 1; i <= m; i++) {
                if (s1[i-1] == s2[j-1]) {
                    curr[i] = prev[i-1] + 1;
                    maxLength = max(maxLength, curr[i]);
                } else {
                    curr[i] = 0;
                }
            }
            prev = curr;
            fill(curr.begin(), curr.end(), 0);
        }
        
        return maxLength;
    }
    
    // Approach 4: Print Longest Common Substring
    // Time Complexity: O(m*n)
    // Space Complexity: O(m*n)
    string printLongestCommonSubstring(string s1, string s2) {
        int m = s1.length(), n = s2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        int maxLength = 0;
        int endingPosI = 0; // ending position in s1
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i-1] == s2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                    if (dp[i][j] > maxLength) {
                        maxLength = dp[i][j];
                        endingPosI = i;
                    }
                } else {
                    dp[i][j] = 0;
                }
            }
        }
        
        // Extract the substring
        if (maxLength == 0) return "";
        return s1.substr(endingPosI - maxLength, maxLength);
    }
    
    // Approach 5: All Longest Common Substrings
    // Time Complexity: O(m*n)
    // Space Complexity: O(m*n + output)
    vector<string> printAllLongestCommonSubstrings(string s1, string s2) {
        int m = s1.length(), n = s2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        int maxLength = 0;
        vector<pair<int, int>> endingPositions; // (i, j) positions where max length ends
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i-1] == s2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                    if (dp[i][j] > maxLength) {
                        maxLength = dp[i][j];
                        endingPositions.clear();
                        endingPositions.push_back({i, j});
                    } else if (dp[i][j] == maxLength && maxLength > 0) {
                        endingPositions.push_back({i, j});
                    }
                } else {
                    dp[i][j] = 0;
                }
            }
        }
        
        vector<string> result;
        set<string> uniqueSubstrings; // To avoid duplicates
        
        for (auto& pos : endingPositions) {
            string substring = s1.substr(pos.first - maxLength, maxLength);
            if (uniqueSubstrings.find(substring) == uniqueSubstrings.end()) {
                uniqueSubstrings.insert(substring);
                result.push_back(substring);
            }
        }
        
        return result;
    }
    
    // Approach 6: Rolling Hash Approach (Advanced)
    // Time Complexity: O(m*n*log(min(m,n))) with binary search
    // Space Complexity: O(min(m,n))
    int longestCommonSubstringRollingHash(string s1, string s2) {
        int m = s1.length(), n = s2.length();
        
        // Binary search on the length
        int left = 0, right = min(m, n);
        int result = 0;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            if (hasCommonSubstringOfLength(s1, s2, mid)) {
                result = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        
        return result;
    }
    
private:
    bool hasCommonSubstringOfLength(string& s1, string& s2, int len) {
        if (len == 0) return true;
        
        const int MOD = 1e9 + 7;
        const int BASE = 31;
        
        // Calculate hash for all substrings of length 'len' in s1
        unordered_set<long long> hashes;
        long long hash = 0;
        long long power = 1;
        
        // Calculate initial hash and power
        for (int i = 0; i < len; i++) {
            hash = (hash * BASE + (s1[i] - 'a' + 1)) % MOD;
            if (i < len - 1) power = (power * BASE) % MOD;
        }
        hashes.insert(hash);
        
        // Rolling hash for s1
        for (int i = len; i < s1.length(); i++) {
            hash = (hash - (s1[i - len] - 'a' + 1) * power % MOD + MOD) % MOD;
            hash = (hash * BASE + (s1[i] - 'a' + 1)) % MOD;
            hashes.insert(hash);
        }
        
        // Check substrings of s2
        hash = 0;
        for (int i = 0; i < len; i++) {
            hash = (hash * BASE + (s2[i] - 'a' + 1)) % MOD;
        }
        if (hashes.count(hash)) return true;
        
        for (int i = len; i < s2.length(); i++) {
            hash = (hash - (s2[i - len] - 'a' + 1) * power % MOD + MOD) % MOD;
            hash = (hash * BASE + (s2[i] - 'a' + 1)) % MOD;
            if (hashes.count(hash)) return true;
        }
        
        return false;
    }
    
public:
    // Approach 7: Suffix Array Approach (Advanced)
    // Time Complexity: O((m+n)*log(m+n))
    // Space Complexity: O(m+n)
    int longestCommonSubstringSuffixArray(string s1, string s2) {
        // Combine strings with a separator
        string combined = s1 + "#" + s2 + "$";
        int n = combined.length();
        
        // Build suffix array
        vector<int> suffixArray = buildSuffixArray(combined);
        vector<int> lcp = buildLCPArray(combined, suffixArray);
        
        int maxLCP = 0;
        int s1Len = s1.length();
        
        // Find maximum LCP between suffixes from different strings
        for (int i = 0; i < n - 1; i++) {
            int pos1 = suffixArray[i];
            int pos2 = suffixArray[i + 1];
            
            // Check if suffixes are from different strings
            bool from1 = (pos1 < s1Len);
            bool from2 = (pos2 < s1Len);
            
            if (from1 != from2) {
                maxLCP = max(maxLCP, lcp[i]);
            }
        }
        
        return maxLCP;
    }
    
private:
    vector<int> buildSuffixArray(string& s) {
        int n = s.length();
        vector<int> suffixArray(n);
        iota(suffixArray.begin(), suffixArray.end(), 0);
        
        sort(suffixArray.begin(), suffixArray.end(), [&](int i, int j) {
            return s.substr(i) < s.substr(j);
        });
        
        return suffixArray;
    }
    
    vector<int> buildLCPArray(string& s, vector<int>& suffixArray) {
        int n = s.length();
        vector<int> lcp(n - 1);
        
        for (int i = 0; i < n - 1; i++) {
            int pos1 = suffixArray[i];
            int pos2 = suffixArray[i + 1];
            
            int commonLen = 0;
            while (pos1 + commonLen < n && pos2 + commonLen < n && 
                   s[pos1 + commonLen] == s[pos2 + commonLen]) {
                commonLen++;
            }
            lcp[i] = commonLen;
        }
        
        return lcp;
    }
    
public:
    // Approach 8: Multiple Strings LCS
    // Time Complexity: O(n^k * L) where k is number of strings, L is average length
    // Space Complexity: O(n^k)
    int longestCommonSubstringMultiple(vector<string>& strings) {
        if (strings.empty()) return 0;
        if (strings.size() == 1) return strings[0].length();
        
        int maxLength = 0;
        string& first = strings[0];
        
        // Try all substrings of the first string
        for (int i = 0; i < first.length(); i++) {
            for (int j = i; j < first.length(); j++) {
                string candidate = first.substr(i, j - i + 1);
                
                // Check if this substring exists in all other strings
                bool existsInAll = true;
                for (int k = 1; k < strings.size(); k++) {
                    if (strings[k].find(candidate) == string::npos) {
                        existsInAll = false;
                        break;
                    }
                }
                
                if (existsInAll) {
                    maxLength = max(maxLength, (int)candidate.length());
                }
            }
        }
        
        return maxLength;
    }
};

// Test function
void testLongestCommonSubstring() {
    Solution sol;
    
    // Test case 1: s1 = "GeeksforGeeks", s2 = "GeeksQuiz"
    string s1_1 = "GeeksforGeeks", s2_1 = "GeeksQuiz";
    cout << "Test 1 - s1=\"" << s1_1 << "\", s2=\"" << s2_1 << "\":" << endl;
    cout << "Recursive: " << sol.longestCommonSubstringRecursive(s1_1, s2_1) << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubstring(s1_1, s2_1) << endl;
    cout << "Space Optimized: " << sol.longestCommonSubstringSpaceOptimized(s1_1, s2_1) << endl;
    cout << "LCS String: \"" << sol.printLongestCommonSubstring(s1_1, s2_1) << "\"" << endl;
    cout << "Rolling Hash: " << sol.longestCommonSubstringRollingHash(s1_1, s2_1) << endl;
    cout << "Suffix Array: " << sol.longestCommonSubstringSuffixArray(s1_1, s2_1) << endl;
    
    auto allLCS1 = sol.printAllLongestCommonSubstrings(s1_1, s2_1);
    cout << "All LCS: ";
    for (const string& lcs : allLCS1) {
        cout << "\"" << lcs << "\" ";
    }
    cout << endl;
    cout << "Expected: 5" << endl << endl;
    
    // Test case 2: s1 = "abcdxyz", s2 = "xyzabcd"
    string s1_2 = "abcdxyz", s2_2 = "xyzabcd";
    cout << "Test 2 - s1=\"" << s1_2 << "\", s2=\"" << s2_2 << "\":" << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubstring(s1_2, s2_2) << endl;
    cout << "LCS String: \"" << sol.printLongestCommonSubstring(s1_2, s2_2) << "\"" << endl;
    cout << "Expected: 4" << endl << endl;
    
    // Test case 3: s1 = "zxabcdezy", s2 = "yzabcdezx"
    string s1_3 = "zxabcdezy", s2_3 = "yzabcdezx";
    cout << "Test 3 - s1=\"" << s1_3 << "\", s2=\"" << s2_3 << "\":" << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubstring(s1_3, s2_3) << endl;
    cout << "LCS String: \"" << sol.printLongestCommonSubstring(s1_3, s2_3) << "\"" << endl;
    cout << "Expected: 6" << endl << endl;
    
    // Test case 4: No common substring
    string s1_4 = "abc", s2_4 = "def";
    cout << "Test 4 - s1=\"" << s1_4 << "\", s2=\"" << s2_4 << "\":" << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubstring(s1_4, s2_4) << endl;
    cout << "LCS String: \"" << sol.printLongestCommonSubstring(s1_4, s2_4) << "\"" << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 5: Multiple common substrings of same length
    string s1_5 = "abcdef", s2_5 = "xabcyz";
    cout << "Test 5 - s1=\"" << s1_5 << "\", s2=\"" << s2_5 << "\":" << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubstring(s1_5, s2_5) << endl;
    
    auto allLCS5 = sol.printAllLongestCommonSubstrings(s1_5, s2_5);
    cout << "All LCS: ";
    for (const string& lcs : allLCS5) {
        cout << "\"" << lcs << "\" ";
    }
    cout << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 6: Multiple strings
    vector<string> strings = {"abcdef", "xabcyz", "123abc789"};
    cout << "Test 6 - Multiple strings:" << endl;
    for (const string& s : strings) {
        cout << "\"" << s << "\" ";
    }
    cout << endl;
    cout << "Multiple strings LCS: " << sol.longestCommonSubstringMultiple(strings) << endl;
    cout << "Expected: 3 (abc)" << endl << endl;
    
    // Test case 7: Edge cases
    string empty = "";
    string single = "a";
    cout << "Test 7 - Edge cases:" << endl;
    cout << "Empty vs Single: " << sol.longestCommonSubstring(empty, single) << endl;
    cout << "Single vs Single (same): " << sol.longestCommonSubstring(single, single) << endl;
    cout << "Single vs Single (different): " << sol.longestCommonSubstring("a", "b") << endl;
    cout << "Expected: 0, 1, 0" << endl << endl;
}

int main() {
    testLongestCommonSubstring();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^(m+n)) - exponential due to trying all positions
   - Space: O(m+n) - recursion stack depth
   - Not practical for large inputs

2. 2D Tabulation:
   - Time: O(m*n) - fill entire DP table
   - Space: O(m*n) - 2D DP table
   - Most commonly used approach

3. Space Optimized:
   - Time: O(m*n) - same computation
   - Space: O(min(m,n)) - only need previous row
   - Best space complexity for just finding length

4. Print LCS:
   - Time: O(m*n) - DP computation
   - Space: O(m*n) - DP table + O(result length)
   - Essential when actual substring is needed

5. Rolling Hash:
   - Time: O(m*n*log(min(m,n))) - binary search with hash verification
   - Space: O(min(m,n)) - hash storage
   - Advanced technique for very large strings

6. Suffix Array:
   - Time: O((m+n)*log(m+n)) - suffix array construction
   - Space: O(m+n) - suffix array and LCP array
   - Most efficient for multiple queries

7. Multiple Strings:
   - Time: O(n^k * L) - where k is number of strings, L is average length
   - Space: O(1) - constant extra space
   - Brute force approach, can be optimized with suffix trees

KEY DIFFERENCES FROM LCS (SUBSEQUENCE):

1. **Contiguity Requirement**: Substring characters must be adjacent
2. **Reset on Mismatch**: dp[i][j] = 0 when characters don't match
3. **No Choice Propagation**: Can't take max of dp[i-1][j] and dp[i][j-1]
4. **Simpler Recurrence**: Only one case when characters match

INTERVIEW INSIGHTS:

1. **Pattern Recognition**: Identify substring vs subsequence requirement
2. **State Definition**: dp[i][j] = length of common substring ending at i,j
3. **Key Insight**: Reset to 0 on mismatch (unlike LCS)
4. **Space Optimization**: Can reduce to O(min(m,n)) easily
5. **Multiple Solutions**: There can be multiple substrings of same max length

RELATED PROBLEMS:
- Longest Common Subsequence (non-contiguous version)
- Longest Repeating Substring
- Longest Palindromic Substring
- Minimum Window Substring
- Substring with Concatenation of All Words

APPLICATIONS:
1. **Plagiarism Detection**: Finding copied text segments
2. **DNA Analysis**: Finding common genetic sequences
3. **Data Deduplication**: Identifying duplicate content blocks
4. **Version Control**: Finding unchanged code blocks
5. **Text Compression**: Identifying repeating patterns

OPTIMIZATION TECHNIQUES:
1. **Early Termination**: Stop if remaining length can't beat current max
2. **Rolling Hash**: For very large strings with multiple queries
3. **Suffix Trees/Arrays**: For multiple string comparisons
4. **Parallel Processing**: Can parallelize the DP computation

COMMON MISTAKES:
1. **Confusing with LCS**: Remember to reset on mismatch
2. **Index Management**: dp[i][j] corresponds to s1[i-1] and s2[j-1]
3. **Result Tracking**: Need to track maximum during computation, not at end
4. **Empty String Handling**: Ensure proper base case handling

INTERVIEW VARIATIONS:
1. **Print All Substrings**: Find all longest common substrings
2. **K-Mismatch**: Allow up to k mismatches in substring
3. **Multiple Strings**: Find LCS among multiple strings
4. **Weighted Characters**: Characters have different importance
5. **Case Insensitive**: Ignore case while comparing
*/
