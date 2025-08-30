# Dynamic Programming

## Overview
Dynamic Programming (DP) is a method for solving complex problems by breaking them down into simpler subproblems. It's applicable to problems exhibiting the properties of overlapping subproblems and optimal substructure.

## Key Concepts

### 1. **Overlapping Subproblems**
- The problem can be broken down into subproblems which are reused several times
- Example: In Fibonacci, F(n) = F(n-1) + F(n-2), we compute F(n-1) and F(n-2) multiple times

### 2. **Optimal Substructure**
- An optimal solution can be constructed from optimal solutions of its subproblems
- Example: Shortest path from A to C through B = Shortest path A to B + Shortest path B to C

### 3. **Memoization vs Tabulation**
- **Memoization (Top-Down)**: Recursive approach with caching
- **Tabulation (Bottom-Up)**: Iterative approach building solutions from base cases

## DP Patterns and Problem Categories

### 1. **Introduction to DP**
- Understanding DP fundamentals
- Fibonacci sequence variations
- Climbing stairs problems

### 2. **1D DP**
- Linear DP problems
- House robber variations
- Jump game problems
- Decode ways

### 3. **2D/3D DP and DP on Grids**
- Grid path problems
- Unique paths variations
- Minimum path sum
- Triangle problems

### 4. **DP on Subsequences**
- Longest Common Subsequence (LCS)
- Longest Increasing Subsequence (LIS)
- Edit distance
- Subset sum problems

### 5. **DP on Strings**
- String matching problems
- Palindrome problems
- Regular expression matching
- Wildcard pattern matching

### 6. **DP on Stocks**
- Best time to buy/sell stocks
- Multiple transaction variations
- Cooldown periods
- Transaction fees

### 7. **DP on LIS (Longest Increasing Subsequence)**
- Classic LIS problem
- Number of LIS
- Russian doll envelopes
- Box stacking

### 8. **MCM (Matrix Chain Multiplication) / Partition DP**
- Matrix chain multiplication
- Palindrome partitioning
- Burst balloons
- Boolean parenthesization

### 9. **DP on Squares**
- Largest square in matrix
- Count square submatrices
- Maximal rectangle

## Common DP Optimization Techniques

### 1. **Space Optimization**
- Reducing 2D DP to 1D when only previous row/column is needed
- Rolling array technique

### 2. **State Compression**
- Using bitmasks for subset DP
- Coordinate compression

### 3. **Monotonic Queue/Stack Optimization**
- Sliding window maximum/minimum
- Range query optimizations

## Interview Strategy

### 1. **Problem Recognition**
- Look for optimal substructure
- Check for overlapping subproblems
- Identify if greedy approach fails

### 2. **Solution Approach**
1. **Identify the state**: What parameters uniquely define a subproblem?
2. **Define recurrence relation**: How to compute current state from previous states?
3. **Base cases**: What are the simplest subproblems?
4. **Order of computation**: Bottom-up or top-down?
5. **Space optimization**: Can we reduce space complexity?

### 3. **Common Mistakes to Avoid**
- Not identifying the correct state representation
- Missing base cases or boundary conditions
- Incorrect recurrence relation
- Not considering space optimization
- Forgetting to handle edge cases

## Time and Space Complexity Patterns

### Common Complexities
- **1D DP**: Usually O(n) time, O(n) or O(1) space
- **2D DP**: Usually O(n²) time, O(n²) or O(n) space
- **String DP**: Often O(n*m) where n,m are string lengths
- **Subset DP**: Often O(n * sum) or O(n * 2^n)

## Practice Strategy

### Beginner Level
1. Start with classic problems (Fibonacci, Climbing Stairs)
2. Master 1D DP problems
3. Understand memoization vs tabulation

### Intermediate Level
1. 2D DP problems (Grid paths, LCS)
2. DP on subsequences
3. String DP problems

### Advanced Level
1. Complex state representation
2. DP with multiple dimensions
3. DP optimizations
4. Digit DP, Probability DP

---

*Dynamic Programming is one of the most important topics for technical interviews. Master the pattern recognition and state transition thinking.*
