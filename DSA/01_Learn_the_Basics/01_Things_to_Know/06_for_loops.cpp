#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: For Loops in C++
TakeUForward: https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/

CONCEPT:
For loops are fundamental control structures used for iteration. They provide a compact way to
execute a block of code repeatedly for a specified number of times or over a range of values.
Understanding different types of for loops is essential for efficient programming and algorithm implementation.

FOR LOOP TYPES:
1. Traditional for loop: for(init; condition; increment)
2. Range-based for loop (C++11): for(auto element : container)
3. Nested for loops: Multiple levels of iteration
4. Infinite for loops: Loops without termination condition

APPROACHES:
1. Basic for loop: Counter-based iteration - O(n) time complexity
2. Range-based for loop: Container iteration - O(n) time complexity
3. Nested loops: Multi-dimensional iteration - O(n²) or higher
4. Loop optimizations: Various techniques for performance improvement
*/

class ForLoops {
public:
    // APPROACH 1: Basic For Loop
    // Time Complexity: O(n) where n is the number of iterations
    // Space Complexity: O(1) - Only loop counter variable
    // Reasoning: Simple counter-based iteration with initialization, condition, and increment
    void basicForLoop() {
        cout << "\n=== Basic For Loop Example ===" << endl;
        
        // Standard for loop syntax: for(initialization; condition; increment/decrement)
        cout << "Counting from 1 to 10:" << endl;
        for (int i = 1; i <= 10; i++) {
            cout << i << " ";
        }
        cout << endl;
        
        // Counting backwards
        cout << "Counting backwards from 10 to 1:" << endl;
        for (int i = 10; i >= 1; i--) {
            cout << i << " ";
        }
        cout << endl;
        
        // Step increment
        cout << "Even numbers from 2 to 20:" << endl;
        for (int i = 2; i <= 20; i += 2) {
            cout << i << " ";
        }
        cout << endl;
        
        // Multiple variables in for loop
        cout << "Multiple variables (i increases, j decreases):" << endl;
        for (int i = 1, j = 10; i <= 5; i++, j--) {
            cout << "i=" << i << ", j=" << j << " ";
        }
        cout << endl;
    }
    
    // APPROACH 2: Range-based For Loop (C++11)
    // Time Complexity: O(n) where n is the number of elements
    // Space Complexity: O(1) - Iterator overhead only
    // Reasoning: Automatic iteration over containers without explicit indexing
    void rangeBasedForLoop() {
        cout << "\n=== Range-based For Loop Example ===" << endl;
        
        // Array iteration
        int arr[] = {10, 20, 30, 40, 50};
        cout << "Array elements: ";
        for (int element : arr) {
            cout << element << " ";
        }
        cout << endl;
        
        // Vector iteration
        vector<string> names = {"Alice", "Bob", "Charlie", "Diana"};
        cout << "Names: ";
        for (const string& name : names) {
            cout << name << " ";
        }
        cout << endl;
        
        // Auto keyword for type deduction
        vector<double> prices = {19.99, 25.50, 12.75, 8.99};
        cout << "Prices: ";
        for (auto price : prices) {
            cout << "$" << price << " ";
        }
        cout << endl;
        
        // Reference to modify elements
        vector<int> numbers = {1, 2, 3, 4, 5};
        cout << "Original numbers: ";
        for (int num : numbers) {
            cout << num << " ";
        }
        cout << endl;
        
        // Modify using reference
        for (int& num : numbers) {
            num *= 2;
        }
        
        cout << "Doubled numbers: ";
        for (int num : numbers) {
            cout << num << " ";
        }
        cout << endl;
        
        // String character iteration
        string text = "Hello";
        cout << "Characters in '" << text << "': ";
        for (char c : text) {
            cout << c << " ";
        }
        cout << endl;
    }
    
    // APPROACH 3: Nested For Loops
    // Time Complexity: O(n²) for 2-level nesting, O(n³) for 3-level, etc.
    // Space Complexity: O(1) - Only loop counter variables
    // Reasoning: Multiple levels of iteration for multi-dimensional problems
    void nestedForLoops() {
        cout << "\n=== Nested For Loops Example ===" << endl;
        
        // 2D pattern printing
        cout << "Rectangle pattern (4x6):" << endl;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 6; j++) {
                cout << "* ";
            }
            cout << endl;
        }
        
        // Triangle pattern
        cout << "\nTriangle pattern:" << endl;
        for (int i = 1; i <= 5; i++) {
            for (int j = 1; j <= i; j++) {
                cout << "* ";
            }
            cout << endl;
        }
        
        // Number triangle
        cout << "\nNumber triangle:" << endl;
        for (int i = 1; i <= 5; i++) {
            for (int j = 1; j <= i; j++) {
                cout << j << " ";
            }
            cout << endl;
        }
        
        // Multiplication table
        cout << "\nMultiplication table (5x5):" << endl;
        for (int i = 1; i <= 5; i++) {
            for (int j = 1; j <= 5; j++) {
                cout << i * j << "\t";
            }
            cout << endl;
        }
        
        // 2D array processing
        cout << "\n2D Array processing:" << endl;
        int matrix[3][4] = {
            {1, 2, 3, 4},
            {5, 6, 7, 8},
            {9, 10, 11, 12}
        };
        
        cout << "Matrix:" << endl;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 4; j++) {
                cout << matrix[i][j] << "\t";
            }
            cout << endl;
        }
        
        // Sum of each row
        cout << "Row sums: ";
        for (int i = 0; i < 3; i++) {
            int rowSum = 0;
            for (int j = 0; j < 4; j++) {
                rowSum += matrix[i][j];
            }
            cout << rowSum << " ";
        }
        cout << endl;
    }
    
    // APPROACH 4: Advanced For Loop Patterns
    // Time Complexity: Varies based on pattern
    // Space Complexity: O(1) to O(n) based on pattern
    // Reasoning: Complex iteration patterns for specific algorithms
    void advancedForLoopPatterns() {
        cout << "\n=== Advanced For Loop Patterns Example ===" << endl;
        
        // Fibonacci sequence generation
        cout << "Fibonacci sequence (first 10 terms): ";
        int a = 0, b = 1;
        cout << a << " " << b << " ";
        for (int i = 2; i < 10; i++) {
            int next = a + b;
            cout << next << " ";
            a = b;
            b = next;
        }
        cout << endl;
        
        // Prime number checking
        cout << "Prime numbers from 2 to 30: ";
        for (int num = 2; num <= 30; num++) {
            bool isPrime = true;
            for (int i = 2; i * i <= num; i++) {
                if (num % i == 0) {
                    isPrime = false;
                    break;
                }
            }
            if (isPrime) {
                cout << num << " ";
            }
        }
        cout << endl;
        
        // Factorial calculation
        cout << "Factorials from 1 to 10:" << endl;
        for (int n = 1; n <= 10; n++) {
            long long factorial = 1;
            for (int i = 1; i <= n; i++) {
                factorial *= i;
            }
            cout << n << "! = " << factorial << endl;
        }
        
        // Digital root calculation
        cout << "\nDigital roots for numbers 1-20:" << endl;
        for (int num = 1; num <= 20; num++) {
            int digitalRoot = num;
            while (digitalRoot >= 10) {
                int sum = 0;
                for (int temp = digitalRoot; temp > 0; temp /= 10) {
                    sum += temp % 10;
                }
                digitalRoot = sum;
            }
            cout << num << " -> " << digitalRoot << " ";
            if (num % 5 == 0) cout << endl;
        }
        cout << endl;
    }
    
    // PRACTICAL EXAMPLE: Array and String Processing
    // Time Complexity: O(n) for single loops, O(n²) for nested
    // Space Complexity: O(1) additional space
    // Reasoning: Real-world applications of for loops in data processing
    void arrayStringProcessing() {
        cout << "\n=== Array and String Processing Example ===" << endl;
        
        // Array statistics
        vector<int> data = {85, 92, 78, 96, 88, 76, 89, 94, 82, 90};
        cout << "Student scores: ";
        for (int score : data) {
            cout << score << " ";
        }
        cout << endl;
        
        // Calculate statistics using for loops
        int sum = 0, max_score = data[0], min_score = data[0];
        for (int score : data) {
            sum += score;
            if (score > max_score) max_score = score;
            if (score < min_score) min_score = score;
        }
        
        double average = static_cast<double>(sum) / data.size();
        cout << "Statistics:" << endl;
        cout << "Sum: " << sum << endl;
        cout << "Average: " << average << endl;
        cout << "Maximum: " << max_score << endl;
        cout << "Minimum: " << min_score << endl;
        
        // Grade distribution
        int gradeCount[5] = {0}; // A, B, C, D, F
        for (int score : data) {
            if (score >= 90) gradeCount[0]++;
            else if (score >= 80) gradeCount[1]++;
            else if (score >= 70) gradeCount[2]++;
            else if (score >= 60) gradeCount[3]++;
            else gradeCount[4]++;
        }
        
        string grades[] = {"A", "B", "C", "D", "F"};
        cout << "Grade distribution:" << endl;
        for (int i = 0; i < 5; i++) {
            cout << "Grade " << grades[i] << ": " << gradeCount[i] << " students" << endl;
        }
        
        // String processing
        string sentence = "The quick brown fox jumps over the lazy dog";
        cout << "\nString processing for: \"" << sentence << "\"" << endl;
        
        // Character frequency
        int charCount[26] = {0};
        for (char c : sentence) {
            if (isalpha(c)) {
                charCount[tolower(c) - 'a']++;
            }
        }
        
        cout << "Character frequencies:" << endl;
        for (int i = 0; i < 26; i++) {
            if (charCount[i] > 0) {
                cout << char('a' + i) << ": " << charCount[i] << " ";
            }
        }
        cout << endl;
        
        // Word count
        int wordCount = 0;
        bool inWord = false;
        for (char c : sentence) {
            if (isalpha(c)) {
                if (!inWord) {
                    wordCount++;
                    inWord = true;
                }
            } else {
                inWord = false;
            }
        }
        cout << "Word count: " << wordCount << endl;
    }
    
    // OPTIMIZATION EXAMPLE: Loop Performance
    // Time Complexity: O(n) with different constant factors
    // Space Complexity: O(1)
    // Reasoning: Demonstrating loop optimization techniques
    void loopOptimization() {
        cout << "\n=== Loop Optimization Example ===" << endl;
        
        const int SIZE = 1000000;
        vector<int> data(SIZE);
        
        // Initialize data
        for (int i = 0; i < SIZE; i++) {
            data[i] = i + 1;
        }
        
        // Measure different loop approaches
        auto start = chrono::high_resolution_clock::now();
        
        // Traditional indexing
        long long sum1 = 0;
        for (int i = 0; i < SIZE; i++) {
            sum1 += data[i];
        }
        
        auto end = chrono::high_resolution_clock::now();
        auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        // Range-based loop
        start = chrono::high_resolution_clock::now();
        long long sum2 = 0;
        for (int value : data) {
            sum2 += value;
        }
        end = chrono::high_resolution_clock::now();
        auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        // Iterator-based loop
        start = chrono::high_resolution_clock::now();
        long long sum3 = 0;
        for (auto it = data.begin(); it != data.end(); ++it) {
            sum3 += *it;
        }
        end = chrono::high_resolution_clock::now();
        auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Performance comparison (processing " << SIZE << " elements):" << endl;
        cout << "Traditional indexing: " << sum1 << " (Time: " << duration1.count() << " μs)" << endl;
        cout << "Range-based loop: " << sum2 << " (Time: " << duration2.count() << " μs)" << endl;
        cout << "Iterator-based loop: " << sum3 << " (Time: " << duration3.count() << " μs)" << endl;
        
        // Loop unrolling example
        cout << "\nLoop unrolling demonstration:" << endl;
        vector<int> small_data = {1, 2, 3, 4, 5, 6, 7, 8};
        
        // Regular loop
        cout << "Regular loop: ";
        for (int i = 0; i < 8; i++) {
            cout << small_data[i] * 2 << " ";
        }
        cout << endl;
        
        // Unrolled loop (processing 2 elements at a time)
        cout << "Unrolled loop (2x): ";
        for (int i = 0; i < 8; i += 2) {
            cout << small_data[i] * 2 << " " << small_data[i+1] * 2 << " ";
        }
        cout << endl;
    }
    
    // SPECIAL CASES: Break, Continue, and Infinite Loops
    // Time Complexity: Varies based on break/continue conditions
    // Space Complexity: O(1)
    // Reasoning: Control flow modification within loops
    void specialLoopCases() {
        cout << "\n=== Special Loop Cases Example ===" << endl;
        
        // Break statement
        cout << "Using break - find first number divisible by 7:" << endl;
        for (int i = 1; i <= 100; i++) {
            if (i % 7 == 0) {
                cout << "Found: " << i << endl;
                break;
            }
        }
        
        // Continue statement
        cout << "Using continue - print odd numbers from 1 to 20:" << endl;
        for (int i = 1; i <= 20; i++) {
            if (i % 2 == 0) {
                continue; // Skip even numbers
            }
            cout << i << " ";
        }
        cout << endl;
        
        // Nested loops with labeled break (using goto as alternative)
        cout << "Nested loops with early termination:" << endl;
        bool found = false;
        for (int i = 1; i <= 5 && !found; i++) {
            for (int j = 1; j <= 5; j++) {
                cout << "(" << i << "," << j << ") ";
                if (i * j == 12) {
                    cout << "Found product 12! ";
                    found = true;
                    break;
                }
            }
            cout << endl;
        }
        
        // Infinite loop with break condition
        cout << "Infinite loop with break condition (countdown from 5):" << endl;
        int countdown = 5;
        for (;;) { // Infinite loop
            cout << countdown << " ";
            countdown--;
            if (countdown < 0) {
                break;
            }
        }
        cout << "Blast off!" << endl;
    }
};

// Test function with comprehensive examples
void runTests() {
    ForLoops fl;
    
    cout << "=== FOR LOOPS IN C++ ===" << endl;
    cout << "Comprehensive guide to for loop variations and applications" << endl;
    
    // Test basic for loops
    fl.basicForLoop();
    
    // Test range-based for loops
    fl.rangeBasedForLoop();
    
    // Test nested for loops
    fl.nestedForLoops();
    
    // Test advanced patterns
    fl.advancedForLoopPatterns();
    
    // Test array and string processing
    fl.arrayStringProcessing();
    
    // Test loop optimization
    fl.loopOptimization();
    
    // Test special cases
    fl.specialLoopCases();
    
    cout << "\n=== INTERACTIVE SECTION ===" << endl;
    cout << "Enter a number to see its multiplication table: ";
    int num;
    cin >> num;
    
    cout << "Multiplication table for " << num << ":" << endl;
    for (int i = 1; i <= 10; i++) {
        cout << num << " x " << i << " = " << (num * i) << endl;
    }
    
    cout << "\nEnter a number to see all its factors: ";
    int factorNum;
    cin >> factorNum;
    
    cout << "Factors of " << factorNum << ": ";
    for (int i = 1; i <= factorNum; i++) {
        if (factorNum % i == 0) {
            cout << i << " ";
        }
    }
    cout << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. FOR LOOP FUNDAMENTALS:
   - Difference between traditional and range-based for loops
   - When to use each type of for loop
   - Loop variable scope and lifetime
   - Initialization, condition, and increment/decrement expressions

2. PERFORMANCE CONSIDERATIONS:
   - Loop optimization techniques and compiler optimizations
   - Cache locality and memory access patterns
   - Loop unrolling and vectorization
   - Avoiding unnecessary computations inside loops

3. NESTED LOOPS COMPLEXITY:
   - Time complexity analysis for nested loops
   - Space complexity considerations
   - Breaking out of nested loops efficiently
   - Alternative approaches to reduce nesting

4. BEST PRACTICES:
   - Prefer range-based loops for container iteration
   - Use const references for read-only access
   - Avoid modifying loop variables inside the loop body
   - Consider loop invariants and move computations outside when possible

5. COMMON PITFALLS:
   - Off-by-one errors in loop conditions
   - Infinite loops due to incorrect termination conditions
   - Modifying containers while iterating
   - Integer overflow in loop counters

6. ADVANCED CONCEPTS:
   - Loop fusion and fission optimizations
   - Parallel loop execution (OpenMP, etc.)
   - Loop-carried dependencies
   - Compiler loop optimizations (vectorization, unrolling)

KEY TAKEAWAYS:
- For loops are essential for iteration and repetitive tasks
- Choose the appropriate loop type based on the use case
- Consider performance implications, especially for nested loops
- Range-based loops provide cleaner, safer iteration over containers
- Always validate loop termination conditions to avoid infinite loops
- Understand time complexity implications of nested loop structures
*/
