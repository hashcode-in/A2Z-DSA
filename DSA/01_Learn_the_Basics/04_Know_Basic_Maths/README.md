# 🔢 Basic Mathematics Problems

This section covers fundamental mathematical operations and number theory concepts that are essential for DSA and coding interviews.

## 📚 Topics Covered

### Core Concepts:
- **Digit Manipulation**: Extracting, counting, and processing individual digits
- **Number Reversal**: Reversing digits while handling edge cases
- **Palindrome Detection**: Checking if numbers read the same forwards and backwards
- **GCD/LCM**: Greatest Common Divisor and Least Common Multiple
- **Prime Numbers**: Checking primality and finding factors
- **Armstrong Numbers**: Numbers equal to sum of their digits raised to power of digit count

## 🎯 Problems in This Section

| Problem | Difficulty | Key Concepts | Time Complexity |
|---------|------------|--------------|-----------------|
| [Count Digits](01_count_digits.cpp) | Easy | Digit extraction, Logarithms | O(log n) |
| [Reverse Number](02_reverse_number.cpp) | Easy | Digit manipulation, Overflow handling | O(log n) |
| [Check Palindrome](03_check_palindrome.cpp) | Easy | Half-reversal technique | O(log n) |
| GCD or HCF | Easy | Euclidean algorithm | O(log min(a,b)) |
| Armstrong Numbers | Easy | Power calculation, Digit processing | O(log n) |
| Print All Divisors | Easy | Square root optimization | O(√n) |
| Check for Prime | Easy | Optimized primality testing | O(√n) |

## 💡 Key Techniques & Patterns

### 1. Digit Extraction Pattern
```cpp
while (n > 0) {
    int digit = n % 10;  // Extract last digit
    // Process digit
    n = n / 10;          // Remove last digit
}
```

### 2. Overflow Handling
```cpp
// Check before multiplication to avoid overflow
if (result > INT_MAX / 10 || (result == INT_MAX / 10 && digit > 7)) {
    return 0;  // Overflow detected
}
```

### 3. Half-Reversal Technique (Palindrome)
```cpp
while (x > reversedHalf) {
    reversedHalf = reversedHalf * 10 + x % 10;
    x /= 10;
}
// Check: x == reversedHalf || x == reversedHalf / 10
```

### 4. Euclidean Algorithm (GCD)
```cpp
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}
```

### 5. Square Root Optimization (Divisors/Prime)
```cpp
for (int i = 1; i * i <= n; i++) {
    if (n % i == 0) {
        // i is a divisor
        if (i != n/i) {
            // n/i is also a divisor (if different from i)
        }
    }
}
```

## 🚀 Interview Tips

### Common Patterns:
1. **Always handle edge cases**: 0, negative numbers, single digits
2. **Watch for integer overflow**: Use appropriate data types or check bounds
3. **Optimize when possible**: Use mathematical properties to reduce complexity
4. **Consider multiple approaches**: Iterative, recursive, mathematical

### Edge Cases to Remember:
- **Zero**: Special case in most problems
- **Negative numbers**: Define behavior clearly
- **Single digits**: Often base cases
- **Large numbers**: Consider overflow scenarios
- **Numbers ending in zero**: Special handling for palindromes

### Time Complexity Patterns:
- **Digit processing**: O(log n) - number of digits
- **Divisor finding**: O(√n) - check up to square root
- **Prime checking**: O(√n) - optimized trial division
- **GCD calculation**: O(log min(a,b)) - Euclidean algorithm

## 🔍 Problem-Solving Approach

### Step 1: Understand the Problem
- What are the input constraints?
- What edge cases need handling?
- What's the expected output format?

### Step 2: Choose the Right Approach
- **Mathematical**: Most efficient, requires mathematical insight
- **String-based**: Simple but uses extra space
- **Iterative**: Good balance of efficiency and readability
- **Recursive**: Shows algorithmic thinking but uses stack space

### Step 3: Handle Edge Cases
- Test with 0, negative numbers, single digits
- Consider integer overflow scenarios
- Verify behavior with boundary values

### Step 4: Optimize
- Can you reduce time complexity?
- Can you reduce space complexity?
- Are there mathematical shortcuts?

## 📈 Complexity Analysis Guide

### Time Complexity:
- **O(1)**: Direct mathematical formulas
- **O(log n)**: Digit-by-digit processing
- **O(√n)**: Divisor/prime checking with square root optimization
- **O(n)**: Brute force approaches (usually can be optimized)

### Space Complexity:
- **O(1)**: Mathematical approaches with constant variables
- **O(log n)**: String conversion or recursive approaches
- **O(n)**: Storing all results (like all divisors)

## 🎓 Learning Path

### Beginner Level:
1. Master digit extraction pattern
2. Understand basic mathematical operations
3. Practice with small numbers first

### Intermediate Level:
1. Learn overflow handling techniques
2. Understand optimization patterns
3. Practice with edge cases

### Advanced Level:
1. Explore mathematical shortcuts
2. Learn number theory concepts
3. Optimize for competitive programming

## 🔗 Related Topics

- **Number Theory**: Prime numbers, GCD, LCM, modular arithmetic
- **Bit Manipulation**: Binary representation, bitwise operations
- **String Processing**: When converting numbers to strings
- **Recursion**: Alternative implementation approaches
- **Dynamic Programming**: For complex number sequence problems

---

**💡 Pro Tip**: Always start with the brute force approach to ensure correctness, then optimize step by step. Mathematical problems often have elegant solutions that significantly improve complexity!
