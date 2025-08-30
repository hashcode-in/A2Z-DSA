# DP on Strings - Complete Guide

This section covers all the essential Dynamic Programming problems on strings from the TakeUForward A2Z DSA Course. These problems form the foundation of string manipulation and pattern matching algorithms commonly asked in technical interviews.

## 📚 Problems Overview

| Problem | File | Difficulty | Key Concept |
|---------|------|------------|-------------|
| DP-26 | [Longest Common Subsequence](01_longest_common_subsequence.cpp) | Medium | Foundation of string DP |
| DP-27 | [Longest Common Substring](02_longest_common_substring.cpp) | Medium | Contiguous matching |
| DP-28 | [Longest Palindromic Subsequence](03_longest_palindromic_subsequence.cpp) | Medium | Palindrome + LCS |
| DP-29 | [Minimum Insertions to Make Palindrome](04_minimum_insertions_make_palindrome.cpp) | Medium | n - LPS formula |
| DP-30 | [Minimum Insertions/Deletions to Convert String](05_minimum_insertions_deletions_convert_string.cpp) | Medium | String transformation |
| DP-31 | [Shortest Common Supersequence](06_shortest_common_supersequence.cpp) | Hard | String merging |
| DP-32 | [Distinct Subsequences](07_distinct_subsequences.cpp) | Hard | Counting DP |
| DP-33 | [Edit Distance](08_edit_distance.cpp) | Hard | Classic Levenshtein |
| DP-34 | [Wildcard Matching](09_wildcard_matching.cpp) | Hard | Pattern matching |

## 🎯 Core Patterns and Techniques

### 1. **Longest Common Subsequence (LCS) Pattern**
- **Foundation**: Most string DP problems build upon LCS
- **Recurrence**: `dp[i][j] = dp[i-1][j-1] + 1` if match, else `max(dp[i-1][j], dp[i][j-1])`
- **Applications**: Used in diff algorithms, bioinformatics, version control

### 2. **String Transformation Pattern**
- **Key Insight**: Use LCS to find minimum operations
- **Formula**: `operations = m + n - 2*LCS` for insert/delete only
- **Extensions**: Edit distance adds replace operation

### 3. **Palindrome Pattern**
- **LPS Formula**: `LPS(s) = LCS(s, reverse(s))`
- **Min Insertions**: `n - LPS(s)`
- **Interval DP**: `dp[i][j]` for substring `s[i...j]`

### 4. **Counting Pattern**
- **Distinct Subsequences**: Count ways to form target from source
- **Key**: When characters match, we have choice to use or skip
- **Recurrence**: `dp[i][j] = dp[i-1][j-1] + dp[i-1][j]` if match

### 5. **Pattern Matching**
- **Wildcards**: Handle `*` (any sequence) and `?` (single char)
- **Multiple Choices**: `*` can match empty, one, or multiple characters
- **Optimization**: Preprocessing and iterative approaches

## 🚀 Space Optimization Techniques

### 1. **Rolling Array Optimization**
```cpp
// From O(m*n) to O(n)
vector<int> prev(n+1), curr(n+1);
// Process row by row, swap prev and curr
```

### 2. **Single Array Optimization**
```cpp
// Process right to left to avoid overwriting
for(int j = n; j >= 1; j--) {
    dp[j] = /* compute based on dp[j-1] and dp[j] */
}
```

### 3. **Dimension Reduction**
```cpp
// Make shorter string the column dimension
if(m > n) {
    swap(str1, str2);
    swap(m, n);
}
```

## 💡 Interview Strategy Guide

### **Level 1: Foundation (Easy-Medium)**
1. **Start with LCS** - Master the basic recurrence
2. **Understand LCS variants** - Substring vs subsequence
3. **Practice reconstruction** - Print the actual LCS/LPS

### **Level 2: Transformation (Medium)**
1. **Master the formulas**:
   - Min operations = `m + n - 2*LCS`
   - Min insertions for palindrome = `n - LPS`
2. **Practice operation reconstruction**
3. **Handle edge cases** (empty strings, identical strings)

### **Level 3: Advanced (Hard)**
1. **Edit Distance** - The ultimate string transformation
2. **Counting Problems** - Distinct subsequences pattern
3. **Pattern Matching** - Wildcard and regex matching

## 🔧 Common Implementation Patterns

### **1. Standard 2D DP Template**
```cpp
vector<vector<int>> dp(m+1, vector<int>(n+1, 0));

// Base cases
for(int i = 0; i <= m; i++) dp[i][0] = /* base value */;
for(int j = 0; j <= n; j++) dp[0][j] = /* base value */;

// Fill DP table
for(int i = 1; i <= m; i++) {
    for(int j = 1; j <= n; j++) {
        if(/* match condition */) {
            dp[i][j] = dp[i-1][j-1] + /* match value */;
        } else {
            dp[i][j] = /* recurrence based on problem */;
        }
    }
}
```

### **2. Space Optimized Template**
```cpp
vector<int> prev(n+1, 0), curr(n+1, 0);

// Initialize base case
for(int j = 0; j <= n; j++) prev[j] = /* base value */;

for(int i = 1; i <= m; i++) {
    curr[0] = /* base value for current row */;
    
    for(int j = 1; j <= n; j++) {
        if(/* match condition */) {
            curr[j] = prev[j-1] + /* match value */;
        } else {
            curr[j] = /* recurrence */;
        }
    }
    
    prev = curr;
}
```

### **3. Reconstruction Template**
```cpp
// After filling DP table, trace back
string result = "";
int i = m, j = n;

while(i > 0 && j > 0) {
    if(/* condition for match */) {
        result = s[i-1] + result;
        i--; j--;
    } else if(/* condition for choice 1 */) {
        i--;
    } else {
        j--;
    }
}

// Handle remaining characters
while(i > 0) { result = s[i-1] + result; i--; }
while(j > 0) { result = t[j-1] + result; j--; }
```

## 🎯 Problem-Specific Tips

### **LCS (DP-26)**
- Foundation for all string DP
- Practice both length calculation and string reconstruction
- Master space optimization techniques

### **Edit Distance (DP-33)**
- Three operations: insert, delete, replace
- Can be reduced to insert/delete only problem
- Practice operation sequence reconstruction

### **Distinct Subsequences (DP-32)**
- Counting problem with two choices when characters match
- Handle overflow with `long long` during computation
- Right-to-left processing for space optimization

### **Wildcard Matching (DP-34)**
- `*` has three choices: empty, one, multiple characters
- Preprocessing to remove consecutive `*`
- Iterative approach for better space complexity

## 📊 Complexity Analysis Summary

| Problem | Time | Space | Space Optimized |
|---------|------|-------|-----------------|
| LCS | O(m×n) | O(m×n) | O(min(m,n)) |
| LPS | O(n²) | O(n²) | O(n) |
| Edit Distance | O(m×n) | O(m×n) | O(min(m,n)) |
| Distinct Subsequences | O(m×n) | O(m×n) | O(n) |
| Wildcard Matching | O(m×n) | O(m×n) | O(n) |

## 🔍 Common Mistakes to Avoid

1. **Index Confusion**: Remember DP indices are 1-based, string indices are 0-based
2. **Base Cases**: Always handle empty string cases properly
3. **Space Optimization Direction**: Process right-to-left for single array optimization
4. **Overflow**: Use `long long` for counting problems
5. **Edge Cases**: Empty strings, identical strings, impossible cases

## 🏆 Advanced Optimizations

### **1. Early Termination**
```cpp
// For impossible cases
if(target.length() > source.length()) return 0;

// Character frequency check
vector<int> freq1(26), freq2(26);
// ... check if transformation is possible
```

### **2. Preprocessing**
```cpp
// Remove consecutive wildcards
string clean = "";
for(char c : pattern) {
    if(c != '*' || clean.empty() || clean.back() != '*') {
        clean += c;
    }
}
```

### **3. Iterative Solutions**
- Two-pointer approach for wildcard matching
- Constant space complexity
- Better for simple patterns

## 🎓 Interview Preparation Checklist

- [ ] Master LCS in all forms (length, reconstruction, space optimized)
- [ ] Understand the relationship between LCS and other problems
- [ ] Practice explaining recurrence relations clearly
- [ ] Be comfortable with space optimization techniques
- [ ] Handle edge cases confidently
- [ ] Know when to use different approaches (DP vs iterative)
- [ ] Practice time/space complexity analysis
- [ ] Understand practical applications of each algorithm

## 🌟 Real-World Applications

- **Version Control**: Git diff algorithms use LCS
- **Bioinformatics**: DNA sequence alignment
- **Spell Checkers**: Edit distance for suggestions
- **File Systems**: Wildcard pattern matching
- **Text Editors**: Find and replace with patterns
- **Data Deduplication**: Finding similar content
- **Natural Language Processing**: Text similarity

---

*This comprehensive guide covers all essential string DP patterns. Master these problems to excel in technical interviews and competitive programming!*
