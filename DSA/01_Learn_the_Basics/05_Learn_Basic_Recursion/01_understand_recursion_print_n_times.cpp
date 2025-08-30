#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Understand Recursion by Print Something N Times

CONCEPT:
This is the most basic recursion problem to understand how recursion works.
We need to print a message (like "Coding Ninjas" or any string) exactly N times using recursion.

KEY INSIGHTS:
1. Base Case: When N becomes 0, stop the recursion
2. Recursive Case: Print the message and call function with N-1
3. Each recursive call reduces the problem size by 1

APPROACHES:
1. Basic Recursion: Print first, then recurse
2. Reverse Recursion: Recurse first, then print
3. Tail Recursion: Optimized for some compilers
4. With Counter: Using additional parameter
5. Iterative: For comparison and understanding
*/

class Solution {
public:
    // APPROACH 1: Basic Recursion - Print first, then recurse
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack
    // Reasoning: Each call adds one frame to call stack, total n frames
    void printNTimesBasic(int n, const string& message = "Coding Ninjas") {
        // Base case: if n is 0 or negative, stop recursion
        if (n <= 0) {
            return;
        }
        
        // Print the message first
        cout << message << endl;
        
        // Recursive call with n-1
        printNTimesBasic(n - 1, message);
    }
    
    // APPROACH 2: Reverse Recursion - Recurse first, then print
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack
    // Reasoning: Same complexity but different execution order
    void printNTimesReverse(int n, const string& message = "Coding Ninjas") {
        // Base case: if n is 0 or negative, stop recursion
        if (n <= 0) {
            return;
        }
        
        // Recursive call first
        printNTimesReverse(n - 1, message);
        
        // Print the message after recursive call returns
        cout << message << endl;
    }
    
    // APPROACH 3: Tail Recursion - Last operation is recursive call
    // Time Complexity: O(n)
    // Space Complexity: O(n) - O(1) if tail call optimization is available
    // Reasoning: Tail recursion can be optimized to iterative by some compilers
    void printNTimesTailRecursion(int n, const string& message = "Coding Ninjas") {
        // Base case: if n is 0 or negative, stop recursion
        if (n <= 0) {
            return;
        }
        
        // Print the message
        cout << message << endl;
        
        // Tail recursive call (last operation)
        printNTimesTailRecursion(n - 1, message);
    }
    
    // APPROACH 4: Using Counter Parameter - More explicit control
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack
    // Reasoning: Uses counter to track current position
    void printNTimesWithCounter(int n, const string& message = "Coding Ninjas", int counter = 1) {
        // Base case: if counter exceeds n, stop recursion
        if (counter > n) {
            return;
        }
        
        // Print the message with counter (optional)
        cout << counter << ". " << message << endl;
        
        // Recursive call with incremented counter
        printNTimesWithCounter(n, message, counter + 1);
    }
    
    // APPROACH 5: Iterative Solution - For comparison
    // Time Complexity: O(n)
    // Space Complexity: O(1) - no call stack overhead
    // Reasoning: Simple loop, no recursion overhead
    void printNTimesIterative(int n, const string& message = "Coding Ninjas") {
        for (int i = 0; i < n; i++) {
            cout << message << endl;
        }
    }
    
    // APPROACH 6: Recursion with Validation and Error Handling
    // Time Complexity: O(n)
    // Space Complexity: O(n) - due to call stack
    // Reasoning: Includes input validation and error handling
    void printNTimesValidated(int n, const string& message = "Coding Ninjas") {
        // Input validation
        if (n < 0) {
            cout << "Error: N cannot be negative!" << endl;
            return;
        }
        
        if (message.empty()) {
            cout << "Error: Message cannot be empty!" << endl;
            return;
        }
        
        // Base case
        if (n == 0) {
            cout << "Completed printing 0 times (nothing to print)" << endl;
            return;
        }
        
        // Recursive case
        cout << message << endl;
        printNTimesValidated(n - 1, message);
    }
};

// Helper function to demonstrate recursion call stack
void demonstrateCallStack(int n, int depth = 0) {
    // Print indentation to show call stack depth
    for (int i = 0; i < depth; i++) {
        cout << "  ";
    }
    cout << "Entering function with n = " << n << " (depth = " << depth << ")" << endl;
    
    // Base case
    if (n <= 0) {
        for (int i = 0; i < depth; i++) {
            cout << "  ";
        }
        cout << "Base case reached, returning..." << endl;
        return;
    }
    
    // Recursive call
    demonstrateCallStack(n - 1, depth + 1);
    
    // After recursive call returns
    for (int i = 0; i < depth; i++) {
        cout << "  ";
    }
    cout << "Returning from function with n = " << n << " (depth = " << depth << ")" << endl;
}

// Test function with comprehensive test cases
void runTests() {
    Solution sol;
    
    cout << "=== UNDERSTAND RECURSION - PRINT N TIMES ===\n\n";
    
    // Test Case 1: Basic functionality
    cout << "Test Case 1: Print 'Hello World' 3 times using basic recursion\n";
    sol.printNTimesBasic(3, "Hello World");
    cout << "\n";
    
    // Test Case 2: Reverse recursion
    cout << "Test Case 2: Print 'Reverse Order' 3 times using reverse recursion\n";
    sol.printNTimesReverse(3, "Reverse Order");
    cout << "\n";
    
    // Test Case 3: With counter
    cout << "Test Case 3: Print with counter 4 times\n";
    sol.printNTimesWithCounter(4, "Numbered Message");
    cout << "\n";
    
    // Test Case 4: Edge case - n = 0
    cout << "Test Case 4: Print 0 times (should print nothing)\n";
    sol.printNTimesBasic(0, "Should not appear");
    cout << "Done with 0 times test\n\n";
    
    // Test Case 5: Edge case - n = 1
    cout << "Test Case 5: Print 1 time\n";
    sol.printNTimesBasic(1, "Single Print");
    cout << "\n";
    
    // Test Case 6: Validation test
    cout << "Test Case 6: Input validation tests\n";
    sol.printNTimesValidated(-1, "Negative test");
    sol.printNTimesValidated(2, "");
    sol.printNTimesValidated(0, "Zero test");
    cout << "\n";
    
    // Test Case 7: Compare iterative vs recursive
    cout << "Test Case 7: Iterative approach (for comparison)\n";
    sol.printNTimesIterative(3, "Iterative Message");
    cout << "\n";
}

// Function to demonstrate recursion concepts
void demonstrateRecursionConcepts() {
    cout << "=== RECURSION CONCEPTS DEMONSTRATION ===\n\n";
    
    cout << "1. Call Stack Visualization (n = 3):\n";
    demonstrateCallStack(3);
    cout << "\n";
    
    cout << "2. Difference between approaches:\n";
    cout << "Basic Recursion (print first, then recurse):\n";
    Solution sol;
    sol.printNTimesBasic(3, "Basic");
    
    cout << "\nReverse Recursion (recurse first, then print):\n";
    sol.printNTimesReverse(3, "Reverse");
    cout << "\n";
    
    cout << "3. Memory Usage Comparison:\n";
    cout << "Recursive: O(n) space due to call stack\n";
    cout << "Iterative: O(1) space, no call stack overhead\n";
}

// Performance analysis function
void performanceAnalysis() {
    cout << "=== PERFORMANCE ANALYSIS ===\n\n";
    
    Solution sol;
    vector<int> testSizes = {10, 100, 1000};
    
    for (int n : testSizes) {
        cout << "Testing with n = " << n << ":\n";
        
        // Time recursive approach
        auto start = chrono::high_resolution_clock::now();
        // Redirect output to null to avoid cluttering
        streambuf* orig = cout.rdbuf();
        cout.rdbuf(nullptr);
        
        sol.printNTimesBasic(n, "Performance Test");
        
        cout.rdbuf(orig);
        auto end = chrono::high_resolution_clock::now();
        
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "Recursive approach: " << duration.count() << " microseconds\n";
        
        // Time iterative approach
        start = chrono::high_resolution_clock::now();
        cout.rdbuf(nullptr);
        
        sol.printNTimesIterative(n, "Performance Test");
        
        cout.rdbuf(orig);
        end = chrono::high_resolution_clock::now();
        
        duration = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "Iterative approach: " << duration.count() << " microseconds\n\n";
    }
}

int main() {
    runTests();
    demonstrateRecursionConcepts();
    performanceAnalysis();
    
    // Interactive testing
    cout << "=== INTERACTIVE TESTING ===\n";
    cout << "Enter number of times to print (0 to exit): ";
    
    int n;
    string message;
    Solution sol;
    
    while (cin >> n && n != 0) {
        if (n < 0) {
            cout << "Please enter a non-negative number.\n";
            continue;
        }
        
        cout << "Enter message to print: ";
        cin.ignore(); // Clear the newline from previous input
        getline(cin, message);
        
        if (message.empty()) {
            message = "Default Message";
        }
        
        cout << "\nUsing basic recursion:\n";
        sol.printNTimesBasic(n, message);
        
        cout << "\nEnter another number (0 to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. RECURSION FUNDAMENTALS:
   - Every recursion needs a base case to prevent infinite recursion
   - Recursive case should move towards the base case
   - Call stack grows with each recursive call

2. BASE CASE ANALYSIS:
   - What happens if we forget the base case? → Stack overflow
   - What happens if base case is wrong? → Incorrect results or infinite recursion
   - Multiple base cases are sometimes needed

3. SPACE COMPLEXITY CONSIDERATION:
   - Each recursive call uses stack space
   - For n calls, space complexity is O(n)
   - Tail recursion optimization can reduce this to O(1) in some languages

4. WHEN TO USE RECURSION:
   - Problems that can be broken into smaller similar subproblems
   - Tree/graph traversals
   - Mathematical computations (factorial, fibonacci)
   - Backtracking problems

5. RECURSION VS ITERATION:
   - Recursion: More intuitive for some problems, but uses more memory
   - Iteration: More memory efficient, but sometimes less readable
   - Some problems are naturally recursive (tree traversal)

6. COMMON PITFALLS:
   - Stack overflow for large inputs
   - Forgetting base case
   - Not progressing towards base case
   - Inefficient recursion (like naive fibonacci)

7. OPTIMIZATION TECHNIQUES:
   - Tail recursion optimization
   - Memoization for overlapping subproblems
   - Converting to iterative when appropriate

8. FOLLOW-UP QUESTIONS:
   - How would you handle very large n to avoid stack overflow?
   - Can you convert this to tail recursion?
   - What's the maximum recursion depth in your language?
   - How would you implement this iteratively?
*/
