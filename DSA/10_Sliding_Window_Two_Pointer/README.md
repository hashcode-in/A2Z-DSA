# Sliding Window & Two Pointer Techniques

## Overview
Sliding Window and Two Pointer techniques are powerful optimization strategies for array/string problems. They help reduce time complexity from O(n²) or O(n³) to O(n) by avoiding redundant computations.

## Key Concepts

### 1. **Sliding Window Technique**
- **Fixed Size Window**: Window size remains constant, slide one element at a time
- **Variable Size Window**: Window size changes based on conditions
- **Applications**: Subarray problems, substring problems, optimization problems

### 2. **Two Pointer Technique**
- **Same Direction**: Both pointers move in same direction (fast/slow pointers)
- **Opposite Direction**: Pointers move towards each other from ends
- **Applications**: Pair problems, palindrome checks, sorted array problems

### 3. **When to Use**
- **Sliding Window**: Contiguous subarray/substring problems
- **Two Pointer**: Pair finding, palindrome, sorted array problems
- **Key Indicators**: "subarray", "substring", "window", "consecutive", "pairs"

## Problem Categories

### 1. **Medium Problems**
- **Fixed Window Size**:
  - Maximum sum of subarray of size k
  - Average of subarrays of size k
  - First negative in every window of size k

- **Variable Window Size**:
  - Longest substring without repeating characters
  - Minimum window substring
  - Longest subarray with sum ≤ k

- **Two Pointer**:
  - Two sum in sorted array
  - Container with most water
  - Remove duplicates from sorted array

### 2. **Hard Problems**
- **Advanced Sliding Window**:
  - Sliding window maximum
  - Minimum window substring with all characters
  - Longest substring with at most k distinct characters

- **Complex Two Pointer**:
  - Trapping rain water
  - Three sum problem
  - Four sum problem

## Common Sliding Window Patterns

### 1. **Fixed Size Window**
```cpp
// Template for fixed size window
int result = 0;
int windowSum = 0;

// Calculate sum of first window
for (int i = 0; i < k; i++) {
    windowSum += arr[i];
}
result = windowSum;

// Slide the window
for (int i = k; i < n; i++) {
    windowSum = windowSum - arr[i - k] + arr[i];
    result = max(result, windowSum);
}
```

### 2. **Variable Size Window (Expand/Contract)**
```cpp
// Template for variable size window
int left = 0, right = 0;
int result = 0;

while (right < n) {
    // Expand window by including arr[right]
    // Update window state
    
    // Contract window while condition is violated
    while (condition_violated) {
        // Remove arr[left] from window
        left++;
    }
    
    // Update result with current window
    result = max(result, right - left + 1);
    right++;
}
```

### 3. **Two Pointer (Opposite Direction)**
```cpp
// Template for two pointer (opposite direction)
int left = 0, right = n - 1;
int result = 0;

while (left < right) {
    if (condition_met) {
        // Update result
        // Move appropriate pointer
    } else if (need_larger_sum) {
        left++;
    } else {
        right--;
    }
}
```

## Common Two Pointer Patterns

### 1. **Fast and Slow Pointers**
- **Cycle Detection**: Floyd's algorithm
- **Middle Element**: Find middle of linked list
- **Remove Duplicates**: In-place array modification

### 2. **Left and Right Pointers**
- **Pair Sum Problems**: Two sum, three sum
- **Palindrome Check**: Check if string is palindrome
- **Container Problems**: Maximum area problems

## Time and Space Complexities

### Sliding Window
- **Time**: O(n) - each element visited at most twice
- **Space**: O(1) to O(k) depending on auxiliary data structures

### Two Pointer
- **Time**: O(n) for single pass, O(n log n) if sorting required
- **Space**: O(1) for most problems

## Problem Recognition Guide

### Use Sliding Window When:
- Problem involves **contiguous** subarrays/substrings
- Keywords: "subarray", "substring", "window", "consecutive"
- Need to find: maximum/minimum/optimal subarray
- Brute force would be O(n²) or O(n³)

### Use Two Pointer When:
- Problem involves **pairs** or **triplets**
- Array is **sorted** or can be sorted
- Need to find elements that satisfy certain conditions
- Keywords: "pair", "two elements", "palindrome"

## Interview Strategy

### 1. **Problem Analysis**
- Identify if it's a subarray/substring problem → Sliding Window
- Identify if it's about pairs/palindromes → Two Pointer
- Check if array is sorted or needs sorting

### 2. **Implementation Steps**
1. **Sliding Window**:
   - Determine if window size is fixed or variable
   - Define window expansion and contraction logic
   - Track window state efficiently

2. **Two Pointer**:
   - Decide pointer movement strategy
   - Handle edge cases (empty array, single element)
   - Consider if sorting is needed

### 3. **Optimization Tips**
- Use hash maps for O(1) lookups in sliding window
- Avoid unnecessary computations in window updates
- Handle edge cases: empty arrays, single elements

## Common Mistakes to Avoid

### Sliding Window
1. **Incorrect window size calculation**
2. **Not handling window contraction properly**
3. **Forgetting to update result after window changes**
4. **Off-by-one errors in indices**

### Two Pointer
1. **Incorrect pointer movement logic**
2. **Not handling duplicates properly**
3. **Missing edge cases (array size < 2)**
4. **Infinite loops due to incorrect conditions**

## Practice Strategy

### Beginner Level
1. **Fixed Size Sliding Window**:
   - Maximum sum subarray of size k
   - Average of subarrays of size k

2. **Basic Two Pointer**:
   - Two sum in sorted array
   - Valid palindrome

### Intermediate Level
1. **Variable Size Sliding Window**:
   - Longest substring without repeating characters
   - Minimum window substring

2. **Advanced Two Pointer**:
   - Container with most water
   - Three sum problem

### Advanced Level
1. **Complex Sliding Window**:
   - Sliding window maximum
   - Substring with concatenation of all words

2. **Multi-pointer Problems**:
   - Four sum problem
   - Trapping rain water

---

*These techniques are essential for optimizing array and string problems. Master the templates and practice recognizing when to apply each technique.*
