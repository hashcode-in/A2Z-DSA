#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Print Name N Times using Recursion

CONCEPT:
This problem is similar to the previous one but specifically focuses on printing a name.
It's a fundamental recursion problem that helps understand the basic structure of recursive functions.

KEY INSIGHTS:
1. Base Case: When N becomes 0, stop the recursion
2. Recursive Case: Print the name and call function with N-1
3. This is a linear recursion with O(n) time and space complexity

APPROACHES:
1. Basic Recursion: Print first, then recurse
2. Reverse Recursion: Recurse first, then print
3. Parameterized Recursion: Using additional parameters
4. Functional Recursion: Return values instead of printing
5. Tail Recursion: Optimized recursive approach
*/

class Solution {
public:
    // APPROACH 1: Basic Recursion - Print first, then recurse
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack depth
    // Reasoning: Each recursive call adds one frame to the call stack
    void printNameBasic(int n, const string& name = "Striver") {
        // Base case: if n is 0 or negative, stop recursion
        if (n <= 0) {
            return;
        }
        
        // Print the name first
        cout << name << endl;
        
        // Recursive call with n-1
        printNameBasic(n - 1, name);
    }
    
    // APPROACH 2: Reverse Recursion - Recurse first, then print
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack depth
    // Reasoning: Same complexity but prints in reverse order of calls
    void printNameReverse(int n, const string& name = "Striver") {
        // Base case: if n is 0 or negative, stop recursion
        if (n <= 0) {
            return;
        }
        
        // Recursive call first
        printNameReverse(n - 1, name);
        
        // Print the name after recursive call returns
        cout << name << endl;
    }
    
    // APPROACH 3: Parameterized Recursion - Using counter
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack depth
    // Reasoning: Uses additional parameter to track progress
    void printNameParameterized(int n, const string& name = "Striver", int current = 1) {
        // Base case: if current exceeds n, stop recursion
        if (current > n) {
            return;
        }
        
        // Print the name with current count
        cout << current << ". " << name << endl;
        
        // Recursive call with incremented counter
        printNameParameterized(n, name, current + 1);
    }
    
    // APPROACH 4: Functional Recursion - Return string instead of printing
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack and string concatenation
    // Reasoning: Builds result string recursively
    string getNameStringRecursive(int n, const string& name = "Striver") {
        // Base case: if n is 0 or negative, return empty string
        if (n <= 0) {
            return "";
        }
        
        // If n is 1, return just the name
        if (n == 1) {
            return name + "\n";
        }
        
        // Recursive case: current name + recursive result
        return name + "\n" + getNameStringRecursive(n - 1, name);
    }
    
    // APPROACH 5: Tail Recursion - Last operation is recursive call
    // Time Complexity: O(n)
    // Space Complexity: O(n) - O(1) if tail call optimization available
    // Reasoning: Tail recursion can be optimized by some compilers
    void printNameTailRecursion(int n, const string& name = "Striver") {
        // Base case: if n is 0 or negative, stop recursion
        if (n <= 0) {
            return;
        }
        
        // Print the name
        cout << name << endl;
        
        // Tail recursive call (last operation)
        printNameTailRecursion(n - 1, name);
    }
    
    // APPROACH 6: Recursion with accumulator pattern
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack
    // Reasoning: Uses accumulator to build result
    void printNameWithAccumulator(int n, const string& name = "Striver", string accumulator = "") {
        // Base case: if n is 0, print accumulated result
        if (n <= 0) {
            if (!accumulator.empty()) {
                cout << accumulator;
            }
            return;
        }
        
        // Add current name to accumulator
        accumulator += name + "\n";
        
        // Recursive call with updated accumulator
        printNameWithAccumulator(n - 1, name, accumulator);
    }
};

// Helper class to demonstrate different recursion patterns
class RecursionPatterns {
public:
    // Pattern 1: Linear Recursion (most common)
    void linearRecursion(int n, const string& name) {
        if (n <= 0) return;
        cout << name << " ";
        linearRecursion(n - 1, name);
    }
    
    // Pattern 2: Binary Recursion (calls itself twice)
    void binaryRecursion(int n, const string& name) {
        if (n <= 0) return;
        if (n == 1) {
            cout << name << " ";
            return;
        }
        
        binaryRecursion(n / 2, name);
        cout << name << " ";
        binaryRecursion(n / 2, name);
    }
    
    // Pattern 3: Multiple Recursion (calls itself multiple times)
    void multipleRecursion(int n, const string& name, int branches = 3) {
        if (n <= 0) return;
        if (n == 1) {
            cout << name << " ";
            return;
        }
        
        for (int i = 0; i < branches; i++) {
            multipleRecursion(n - 1, name, branches);
        }
        cout << name << " ";
    }
};

// Function to analyze recursion call stack
void analyzeCallStack(int n, const string& name, int depth = 0, const string& phase = "entering") {
    // Print indentation based on depth
    string indent(depth * 2, ' ');
    cout << indent << phase << " function: n=" << n << ", depth=" << depth << endl;
    
    // Base case
    if (n <= 0) {
        cout << indent << "base case reached" << endl;
        return;
    }
    
    // Before recursive call
    cout << indent << "printing: " << name << endl;
    
    // Recursive call
    analyzeCallStack(n - 1, name, depth + 1, "entering");
    
    // After recursive call returns
    cout << indent << "returning from depth " << depth << endl;
}

// Test function with comprehensive test cases
void runTests() {
    Solution sol;
    
    cout << "=== PRINT NAME N TIMES - COMPREHENSIVE TESTING ===\n\n";
    
    // Test Case 1: Basic functionality
    cout << "Test Case 1: Print 'Alice' 3 times using basic recursion\n";
    sol.printNameBasic(3, "Alice");
    cout << "\n";
    
    // Test Case 2: Reverse recursion
    cout << "Test Case 2: Print 'Bob' 3 times using reverse recursion\n";
    sol.printNameReverse(3, "Bob");
    cout << "\n";
    
    // Test Case 3: Parameterized recursion
    cout << "Test Case 3: Print 'Charlie' 4 times with counter\n";
    sol.printNameParameterized(4, "Charlie");
    cout << "\n";
    
    // Test Case 4: Functional recursion
    cout << "Test Case 4: Get 'Diana' 3 times as string\n";
    string result = sol.getNameStringRecursive(3, "Diana");
    cout << result << "\n";
    
    // Test Case 5: Edge cases
    cout << "Test Case 5: Edge cases\n";
    cout << "n = 0 (should print nothing):\n";
    sol.printNameBasic(0, "Should not appear");
    cout << "Done with n=0 test\n";
    
    cout << "n = 1 (should print once):\n";
    sol.printNameBasic(1, "Single print");
    cout << "\n";
    
    // Test Case 6: Different names
    cout << "Test Case 6: Different names\n";
    vector<string> names = {"John", "Jane", "Alex", "Sarah"};
    for (const string& name : names) {
        cout << "Printing " << name << " 2 times:\n";
        sol.printNameBasic(2, name);
        cout << "\n";
    }
}

// Function to demonstrate recursion concepts
void demonstrateRecursionConcepts() {
    cout << "=== RECURSION CONCEPTS DEMONSTRATION ===\n\n";
    
    cout << "1. Call Stack Analysis (n=3, name='Demo'):\n";
    analyzeCallStack(3, "Demo");
    cout << "\n";
    
    cout << "2. Different Recursion Patterns:\n";
    RecursionPatterns patterns;
    
    cout << "Linear Recursion (n=4): ";
    patterns.linearRecursion(4, "L");
    cout << "\n";
    
    cout << "Binary Recursion (n=4): ";
    patterns.binaryRecursion(4, "B");
    cout << "\n";
    
    cout << "3. Memory Usage Visualization:\n";
    cout << "Each recursive call uses stack memory\n";
    cout << "Maximum stack depth = n\n";
    cout << "Total space complexity = O(n)\n";
}

// Performance comparison function
void performanceComparison() {
    cout << "=== PERFORMANCE COMPARISON ===\n\n";
    
    Solution sol;
    vector<int> testSizes = {100, 1000, 5000};
    
    for (int n : testSizes) {
        cout << "Testing with n = " << n << ":\n";
        
        // Redirect output to measure time without printing
        streambuf* orig = cout.rdbuf();
        cout.rdbuf(nullptr);
        
        // Test basic recursion
        auto start = chrono::high_resolution_clock::now();
        sol.printNameBasic(n, "Performance");
        auto end = chrono::high_resolution_clock::now();
        
        cout.rdbuf(orig);
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "Basic recursion: " << duration.count() << " microseconds\n";
        
        // Test tail recursion
        cout.rdbuf(nullptr);
        start = chrono::high_resolution_clock::now();
        sol.printNameTailRecursion(n, "Performance");
        end = chrono::high_resolution_clock::now();
        
        cout.rdbuf(orig);
        duration = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "Tail recursion: " << duration.count() << " microseconds\n";
        
        // Test functional recursion (more expensive due to string operations)
        cout.rdbuf(nullptr);
        start = chrono::high_resolution_clock::now();
        string result = sol.getNameStringRecursive(min(n, 1000), "Performance"); // Limit to avoid memory issues
        end = chrono::high_resolution_clock::now();
        
        cout.rdbuf(orig);
        duration = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "Functional recursion: " << duration.count() << " microseconds\n\n";
    }
}

// Function to demonstrate stack overflow prevention
void demonstrateStackOverflowPrevention() {
    cout << "=== STACK OVERFLOW PREVENTION ===\n\n";
    
    cout << "1. Iterative alternative for large n:\n";
    auto printNameIterative = [](int n, const string& name) {
        for (int i = 0; i < n; i++) {
            cout << name << endl;
        }
    };
    
    cout << "Printing 'Iterative' 5 times using loop:\n";
    printNameIterative(5, "Iterative");
    
    cout << "\n2. Tail recursion optimization (compiler dependent):\n";
    cout << "Some compilers can optimize tail recursion to iteration\n";
    cout << "This reduces space complexity from O(n) to O(1)\n";
    
    cout << "\n3. Maximum recursion depth considerations:\n";
    cout << "C++ typical stack size: ~1MB\n";
    cout << "Approximate max recursion depth: ~10,000-50,000 calls\n";
    cout << "For larger n, use iterative approach\n";
}

int main() {
    runTests();
    demonstrateRecursionConcepts();
    performanceComparison();
    demonstrateStackOverflowPrevention();
    
    // Interactive testing
    cout << "\n=== INTERACTIVE TESTING ===\n";
    cout << "Enter number of times to print name (0 to exit): ";
    
    int n;
    string name;
    Solution sol;
    
    while (cin >> n && n != 0) {
        if (n < 0) {
            cout << "Please enter a non-negative number.\n";
            continue;
        }
        
        if (n > 10000) {
            cout << "Warning: Large n might cause stack overflow. Limiting to 10000.\n";
            n = 10000;
        }
        
        cout << "Enter name to print: ";
        cin >> name;
        
        if (name.empty()) {
            name = "DefaultName";
        }
        
        cout << "\nChoose approach:\n";
        cout << "1. Basic recursion\n";
        cout << "2. Reverse recursion\n";
        cout << "3. Parameterized recursion\n";
        cout << "4. Functional recursion\n";
        cout << "Enter choice (1-4): ";
        
        int choice;
        cin >> choice;
        
        cout << "\nResult:\n";
        switch (choice) {
            case 1:
                sol.printNameBasic(n, name);
                break;
            case 2:
                sol.printNameReverse(n, name);
                break;
            case 3:
                sol.printNameParameterized(n, name);
                break;
            case 4:
                cout << sol.getNameStringRecursive(n, name);
                break;
            default:
                cout << "Invalid choice, using basic recursion:\n";
                sol.printNameBasic(n, name);
        }
        
        cout << "\nEnter another number (0 to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. RECURSION FUNDAMENTALS:
   - Base case prevents infinite recursion
   - Recursive case must progress toward base case
   - Each call consumes stack space

2. DIFFERENT APPROACHES COMPARISON:
   - Basic vs Reverse: Same complexity, different execution order
   - Parameterized: Useful when you need to track position/count
   - Functional: Returns result instead of side effects (printing)
   - Tail recursion: Can be optimized by compiler

3. SPACE COMPLEXITY ANALYSIS:
   - Call stack depth = n
   - Each frame stores local variables and return address
   - Total space = O(n) for the call stack

4. WHEN TO USE EACH APPROACH:
   - Basic: Most straightforward, good for learning
   - Reverse: When you need reverse order processing
   - Parameterized: When you need additional state tracking
   - Functional: When you want pure functions without side effects

5. OPTIMIZATION CONSIDERATIONS:
   - Tail recursion optimization (compiler dependent)
   - For very large n, consider iterative approach
   - Stack overflow prevention for production code

6. COMMON INTERVIEW QUESTIONS:
   - "Can you convert this to iterative?"
   - "What happens if n is very large?"
   - "How would you optimize this?"
   - "What's the space complexity and why?"

7. PRACTICAL APPLICATIONS:
   - This pattern appears in tree traversals
   - Useful in divide-and-conquer algorithms
   - Foundation for more complex recursive problems

8. ERROR HANDLING:
   - Input validation (negative n)
   - Stack overflow prevention
   - Empty string handling
*/
