# Learn Basic Recursion

## Overview
This section covers fundamental recursion concepts and problems. Recursion is a programming technique where a function calls itself to solve smaller instances of the same problem.

## Key Concepts

### 1. **Base Case**
- Every recursive function must have a base case to prevent infinite recursion
- The condition where the function stops calling itself

### 2. **Recursive Case**
- The part where the function calls itself with modified parameters
- Should move towards the base case

### 3. **Call Stack**
- Each recursive call is added to the call stack
- Understanding stack overflow and space complexity

### 4. **Types of Recursion**
- **Linear Recursion**: Function calls itself once
- **Binary Recursion**: Function calls itself twice
- **Tail Recursion**: Recursive call is the last operation

## Problems in This Section

1. **Understand Recursion by Print Something N Times**
2. **Print Name N Times using Recursion**
3. **Print 1 to N using Recursion**
4. **Print N to 1 using Recursion**
5. **Sum of First N Numbers**
6. **Factorial of N Numbers**
7. **Reverse an Array using Recursion**
8. **Check if a String is Palindrome or Not**
9. **Fibonacci Number**

## Interview Tips

### Time Complexity Analysis
- **Recurrence Relations**: Master method, substitution method
- **Tree Method**: Draw recursion tree to analyze complexity
- **Space Complexity**: Consider call stack depth

### Common Patterns
1. **Divide and Conquer**: Break problem into smaller subproblems
2. **Backtracking**: Try all possibilities, backtrack on failure
3. **Memoization**: Store results to avoid recomputation

### Optimization Techniques
1. **Tail Recursion Optimization**: Convert to iterative
2. **Memoization**: Dynamic programming approach
3. **Iterative Conversion**: Sometimes more efficient

## Complexity Analysis Guide

### Time Complexity Patterns
- **T(n) = T(n-1) + O(1)** → O(n) - Linear recursion
- **T(n) = 2T(n-1) + O(1)** → O(2^n) - Binary recursion
- **T(n) = T(n-1) + T(n-2) + O(1)** → O(φ^n) - Fibonacci-like

### Space Complexity
- **Call Stack Depth**: Maximum depth of recursion
- **Auxiliary Space**: Extra space used by algorithm
- **Total Space**: Call stack + auxiliary space

## Best Practices

1. **Always define base case first**
2. **Ensure progress towards base case**
3. **Consider iterative alternatives for better space complexity**
4. **Use memoization for overlapping subproblems**
5. **Be aware of stack overflow for large inputs**

## Common Mistakes to Avoid

1. **Missing base case** → Infinite recursion
2. **Incorrect base case** → Wrong results
3. **Not progressing towards base case** → Infinite recursion
4. **Stack overflow** → Use iterative approach for large inputs
5. **Redundant calculations** → Use memoization

---

*This section builds the foundation for more advanced topics like Dynamic Programming, Tree Traversals, and Graph Algorithms.*
