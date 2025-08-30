#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: If-Else Statements in C++
TakeUForward: https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/

CONCEPT:
Conditional statements are fundamental control structures that allow programs to make decisions
based on certain conditions. They enable different code paths to be executed depending on
whether specific conditions are true or false.

TYPES OF CONDITIONAL STATEMENTS:
1. Simple if statement
2. if-else statement
3. if-else if-else ladder
4. Nested if statements
5. Ternary operator (conditional operator)

APPROACHES:
1. Basic if-else: Simple binary decision making - O(1)/O(1)
2. if-else if ladder: Multiple condition checking - O(1)/O(1)
3. Nested conditions: Complex decision trees - O(1)/O(1)
4. Ternary operator: Compact conditional assignment - O(1)/O(1)
*/

class ConditionalStatements {
public:
    // APPROACH 1: Simple if-else statement
    // Time Complexity: O(1) - Single condition check
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Basic conditional logic with binary decision
    void simpleIfElse(int number) {
        cout << "\n=== Simple If-Else Example ===" << endl;
        cout << "Number: " << number << endl;
        
        if (number > 0) {
            cout << "The number is positive" << endl;
        } else {
            cout << "The number is non-positive (zero or negative)" << endl;
        }
    }
    
    // APPROACH 2: if-else if-else ladder
    // Time Complexity: O(1) - Sequential condition checking (worst case checks all conditions)
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Multiple conditions checked in sequence until one matches
    void ifElseIfLadder(int number) {
        cout << "\n=== If-Else If-Else Ladder Example ===" << endl;
        cout << "Number: " << number << endl;
        
        if (number > 0) {
            cout << "The number is positive" << endl;
        } else if (number < 0) {
            cout << "The number is negative" << endl;
        } else {
            cout << "The number is zero" << endl;
        }
    }
    
    // APPROACH 3: Nested if statements
    // Time Complexity: O(1) - Nested condition checking
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Conditions within conditions for complex decision making
    void nestedIfStatements(int age, bool hasLicense) {
        cout << "\n=== Nested If Statements Example ===" << endl;
        cout << "Age: " << age << ", Has License: " << (hasLicense ? "Yes" : "No") << endl;
        
        if (age >= 18) {
            cout << "You are an adult." << endl;
            if (hasLicense) {
                cout << "You can drive a car!" << endl;
            } else {
                cout << "You need to get a driving license first." << endl;
            }
        } else {
            cout << "You are a minor and cannot drive." << endl;
        }
    }
    
    // APPROACH 4: Ternary operator (conditional operator)
    // Time Complexity: O(1) - Single condition evaluation
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Compact way to write simple if-else statements
    void ternaryOperator(int a, int b) {
        cout << "\n=== Ternary Operator Example ===" << endl;
        cout << "a = " << a << ", b = " << b << endl;
        
        // Simple ternary operator
        int max = (a > b) ? a : b;
        cout << "Maximum using ternary: " << max << endl;
        
        // Nested ternary operator (use sparingly for readability)
        string result = (a > b) ? "a is greater" : 
                       (a < b) ? "b is greater" : 
                       "both are equal";
        cout << "Comparison result: " << result << endl;
    }
    
    // PRACTICAL EXAMPLE: Grade calculator
    // Time Complexity: O(1) - Single condition check sequence
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Real-world application of if-else ladder
    char calculateGrade(int marks) {
        cout << "\n=== Grade Calculator Example ===" << endl;
        cout << "Marks: " << marks << endl;
        
        char grade;
        if (marks >= 90) {
            grade = 'A';
        } else if (marks >= 80) {
            grade = 'B';
        } else if (marks >= 70) {
            grade = 'C';
        } else if (marks >= 60) {
            grade = 'D';
        } else {
            grade = 'F';
        }
        
        cout << "Grade: " << grade << endl;
        return grade;
    }
    
    // PRACTICAL EXAMPLE: Number classification
    // Time Complexity: O(1) - Multiple independent condition checks
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Demonstrates multiple property checking
    void classifyNumber(int num) {
        cout << "\n=== Number Classification Example ===" << endl;
        cout << "Number: " << num << endl;
        
        // Check multiple properties
        if (num == 0) {
            cout << "The number is zero" << endl;
            return;
        }
        
        // Sign check
        if (num > 0) {
            cout << "Sign: Positive" << endl;
        } else {
            cout << "Sign: Negative" << endl;
            num = abs(num); // Work with absolute value for further checks
        }
        
        // Even/Odd check
        if (num % 2 == 0) {
            cout << "Parity: Even" << endl;
        } else {
            cout << "Parity: Odd" << endl;
        }
        
        // Range check
        if (num >= 1 && num <= 10) {
            cout << "Range: Single digit" << endl;
        } else if (num >= 11 && num <= 99) {
            cout << "Range: Double digit" << endl;
        } else {
            cout << "Range: Multiple digits" << endl;
        }
    }
    
    // ADVANCED EXAMPLE: Leap year checker
    // Time Complexity: O(1) - Fixed number of condition checks
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Complex logical conditions with multiple criteria
    bool isLeapYear(int year) {
        cout << "\n=== Leap Year Checker Example ===" << endl;
        cout << "Year: " << year << endl;
        
        bool leap;
        
        // Leap year logic:
        // 1. Divisible by 4 AND
        // 2. If divisible by 100, then must also be divisible by 400
        if (year % 4 == 0) {
            if (year % 100 == 0) {
                if (year % 400 == 0) {
                    leap = true;  // Divisible by 400
                } else {
                    leap = false; // Divisible by 100 but not 400
                }
            } else {
                leap = true;      // Divisible by 4 but not 100
            }
        } else {
            leap = false;         // Not divisible by 4
        }
        
        cout << year << " is " << (leap ? "" : "not ") << "a leap year" << endl;
        return leap;
    }
    
    // OPTIMIZATION EXAMPLE: Short-circuit evaluation
    // Time Complexity: O(1) - Optimized condition checking
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Demonstrates logical operators and short-circuit evaluation
    void shortCircuitEvaluation(int x, int y) {
        cout << "\n=== Short-Circuit Evaluation Example ===" << endl;
        cout << "x = " << x << ", y = " << y << endl;
        
        // Logical AND (&&) - second condition not evaluated if first is false
        if (x > 0 && y / x > 2) {  // Safe division due to short-circuit
            cout << "Both conditions are true" << endl;
        } else {
            cout << "At least one condition is false" << endl;
        }
        
        // Logical OR (||) - second condition not evaluated if first is true
        if (x == 0 || y / x < 5) {  // Safe division due to short-circuit
            cout << "At least one condition is true" << endl;
        } else {
            cout << "Both conditions are false" << endl;
        }
    }
};

// Test function with comprehensive examples
void runTests() {
    ConditionalStatements cs;
    
    cout << "=== CONDITIONAL STATEMENTS IN C++ ===" << endl;
    cout << "Demonstrating various types of if-else statements" << endl;
    
    // Test simple if-else
    cs.simpleIfElse(5);
    cs.simpleIfElse(-3);
    cs.simpleIfElse(0);
    
    // Test if-else if ladder
    cs.ifElseIfLadder(10);
    cs.ifElseIfLadder(-5);
    cs.ifElseIfLadder(0);
    
    // Test nested if statements
    cs.nestedIfStatements(20, true);
    cs.nestedIfStatements(20, false);
    cs.nestedIfStatements(16, true);
    
    // Test ternary operator
    cs.ternaryOperator(15, 10);
    cs.ternaryOperator(5, 8);
    cs.ternaryOperator(7, 7);
    
    // Test grade calculator
    cs.calculateGrade(95);
    cs.calculateGrade(75);
    cs.calculateGrade(55);
    
    // Test number classification
    cs.classifyNumber(42);
    cs.classifyNumber(-7);
    cs.classifyNumber(0);
    cs.classifyNumber(123);
    
    // Test leap year checker
    cs.isLeapYear(2024);
    cs.isLeapYear(1900);
    cs.isLeapYear(2000);
    cs.isLeapYear(2023);
    
    // Test short-circuit evaluation
    cs.shortCircuitEvaluation(4, 10);
    cs.shortCircuitEvaluation(0, 10);  // Demonstrates safe division
    
    cout << "\n=== INTERACTIVE SECTION ===" << endl;
    cout << "Try entering your own values:" << endl;
    
    int userNumber;
    cout << "Enter a number to classify: ";
    cin >> userNumber;
    cs.classifyNumber(userNumber);
    
    int userYear;
    cout << "Enter a year to check if it's a leap year: ";
    cin >> userYear;
    cs.isLeapYear(userYear);
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. CONDITIONAL LOGIC FUNDAMENTALS:
   - Explain the difference between if, if-else, and if-else if ladder
   - When to use nested conditions vs. logical operators
   - Performance implications of condition ordering

2. BEST PRACTICES:
   - Keep conditions simple and readable
   - Use logical operators (&&, ||) for compound conditions
   - Avoid deeply nested if statements (consider early returns)
   - Use ternary operator for simple assignments only

3. COMMON PITFALLS:
   - Assignment (=) vs. comparison (==) operators
   - Integer division by zero
   - Floating-point equality comparisons
   - Short-circuit evaluation understanding

4. OPTIMIZATION TECHNIQUES:
   - Order conditions by likelihood (most common first)
   - Use short-circuit evaluation for performance
   - Consider switch statements for multiple discrete values
   - Early return to reduce nesting

5. REAL-WORLD APPLICATIONS:
   - Input validation
   - Business logic implementation
   - Error handling and edge case management
   - State machine implementations

6. ADVANCED CONCEPTS:
   - Ternary operator chaining (use sparingly)
   - Logical operator precedence
   - Implicit type conversions in conditions
   - Compiler optimizations for conditional code

KEY TAKEAWAYS:
- Conditional statements are fundamental for program flow control
- Choose the right type based on complexity and readability
- Always consider edge cases and error conditions
- Performance matters in tight loops with conditions
- Readability is often more important than clever optimizations
*/
