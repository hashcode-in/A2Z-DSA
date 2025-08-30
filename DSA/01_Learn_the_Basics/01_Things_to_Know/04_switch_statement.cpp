#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Switch Statements in C++
TakeUForward: https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/

CONCEPT:
Switch statement is a multi-way branch statement that provides an efficient way to transfer control
to different parts of code based on the value of an expression. It's particularly useful when you
need to compare a variable against many constants.

SWITCH STATEMENT FEATURES:
1. More efficient than if-else ladder for multiple discrete values
2. Works with integral types (int, char, enum) and strings (C++11+)
3. Uses jump table for O(1) access in many cases
4. Requires break statements to prevent fall-through
5. Supports default case for unmatched values

APPROACHES:
1. Basic switch: Simple value matching - O(1)/O(1)
2. Switch with fall-through: Multiple cases sharing code - O(1)/O(1)
3. Switch with functions: Organized code structure - O(1)/O(1)
4. Nested switch: Complex decision trees - O(1)/O(1)
*/

class SwitchStatements {
public:
    // APPROACH 1: Basic switch statement
    // Time Complexity: O(1) - Direct jump to case (compiler optimization)
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Switch uses jump table for constant time access
    void basicSwitch(int day) {
        cout << "\n=== Basic Switch Example ===" << endl;
        cout << "Day number: " << day << endl;
        cout << "Day name: ";
        
        switch (day) {
            case 1:
                cout << "Monday" << endl;
                break;
            case 2:
                cout << "Tuesday" << endl;
                break;
            case 3:
                cout << "Wednesday" << endl;
                break;
            case 4:
                cout << "Thursday" << endl;
                break;
            case 5:
                cout << "Friday" << endl;
                break;
            case 6:
                cout << "Saturday" << endl;
                break;
            case 7:
                cout << "Sunday" << endl;
                break;
            default:
                cout << "Invalid day number!" << endl;
                break;
        }
    }
    
    // APPROACH 2: Switch with fall-through (intentional)
    // Time Complexity: O(1) - Single jump, multiple executions
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Fall-through allows multiple cases to share the same code
    void switchWithFallThrough(char grade) {
        cout << "\n=== Switch with Fall-Through Example ===" << endl;
        cout << "Grade: " << grade << endl;
        cout << "Performance: ";
        
        switch (grade) {
            case 'A':
            case 'a':
                cout << "Excellent!" << endl;
                break;
            case 'B':
            case 'b':
                cout << "Good!" << endl;
                break;
            case 'C':
            case 'c':
                cout << "Average" << endl;
                break;
            case 'D':
            case 'd':
                cout << "Below Average" << endl;
                break;
            case 'F':
            case 'f':
                cout << "Fail" << endl;
                break;
            default:
                cout << "Invalid grade!" << endl;
                break;
        }
    }
    
    // APPROACH 3: Switch with function calls
    // Time Complexity: O(1) for switch + O(f) for function execution
    // Space Complexity: O(1) - No extra space for switch logic
    // Reasoning: Organized code structure with function delegation
    void switchWithFunctions(int operation) {
        cout << "\n=== Switch with Functions Example ===" << endl;
        cout << "Calculator Operation: " << operation << endl;
        
        double a = 10.0, b = 5.0;
        cout << "Numbers: a = " << a << ", b = " << b << endl;
        cout << "Result: ";
        
        switch (operation) {
            case 1:
                performAddition(a, b);
                break;
            case 2:
                performSubtraction(a, b);
                break;
            case 3:
                performMultiplication(a, b);
                break;
            case 4:
                performDivision(a, b);
                break;
            case 5:
                performModulo((int)a, (int)b);
                break;
            default:
                cout << "Invalid operation!" << endl;
                break;
        }
    }
    
    // APPROACH 4: Nested switch statements
    // Time Complexity: O(1) - Two sequential constant-time operations
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Complex decision making with multiple criteria
    void nestedSwitch(char category, int subcategory) {
        cout << "\n=== Nested Switch Example ===" << endl;
        cout << "Category: " << category << ", Subcategory: " << subcategory << endl;
        cout << "Item: ";
        
        switch (category) {
            case 'F': // Food
                switch (subcategory) {
                    case 1:
                        cout << "Pizza" << endl;
                        break;
                    case 2:
                        cout << "Burger" << endl;
                        break;
                    case 3:
                        cout << "Pasta" << endl;
                        break;
                    default:
                        cout << "Unknown food item" << endl;
                        break;
                }
                break;
                
            case 'D': // Drinks
                switch (subcategory) {
                    case 1:
                        cout << "Coffee" << endl;
                        break;
                    case 2:
                        cout << "Tea" << endl;
                        break;
                    case 3:
                        cout << "Juice" << endl;
                        break;
                    default:
                        cout << "Unknown drink" << endl;
                        break;
                }
                break;
                
            case 'S': // Snacks
                switch (subcategory) {
                    case 1:
                        cout << "Chips" << endl;
                        break;
                    case 2:
                        cout << "Cookies" << endl;
                        break;
                    case 3:
                        cout << "Nuts" << endl;
                        break;
                    default:
                        cout << "Unknown snack" << endl;
                        break;
                }
                break;
                
            default:
                cout << "Unknown category" << endl;
                break;
        }
    }
    
    // PRACTICAL EXAMPLE: Menu-driven program
    // Time Complexity: O(1) - Constant time menu selection
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Real-world application of switch for user interfaces
    void menuDrivenProgram() {
        cout << "\n=== Menu-Driven Program Example ===" << endl;
        cout << "=== STUDENT MANAGEMENT SYSTEM ===" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. View Students" << endl;
        cout << "3. Update Student" << endl;
        cout << "4. Delete Student" << endl;
        cout << "5. Search Student" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice (1-6): ";
        
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Adding new student..." << endl;
                cout << "Feature: Add student functionality would be implemented here" << endl;
                break;
                
            case 2:
                cout << "Displaying all students..." << endl;
                cout << "Feature: View students functionality would be implemented here" << endl;
                break;
                
            case 3:
                cout << "Updating student information..." << endl;
                cout << "Feature: Update student functionality would be implemented here" << endl;
                break;
                
            case 4:
                cout << "Deleting student..." << endl;
                cout << "Feature: Delete student functionality would be implemented here" << endl;
                break;
                
            case 5:
                cout << "Searching for student..." << endl;
                cout << "Feature: Search student functionality would be implemented here" << endl;
                break;
                
            case 6:
                cout << "Exiting program..." << endl;
                cout << "Thank you for using Student Management System!" << endl;
                break;
                
            default:
                cout << "Invalid choice! Please enter a number between 1-6." << endl;
                break;
        }
    }
    
    // ADVANCED EXAMPLE: State machine using switch
    // Time Complexity: O(1) - Constant time state transition
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Demonstrates switch for state management
    void stateMachine(char currentState, char input) {
        cout << "\n=== State Machine Example ===" << endl;
        cout << "Current State: " << currentState << ", Input: " << input << endl;
        cout << "Next State: ";
        
        switch (currentState) {
            case 'S': // Start state
                switch (input) {
                    case '0':
                        cout << "S (Stay in start state)" << endl;
                        break;
                    case '1':
                        cout << "A (Move to state A)" << endl;
                        break;
                    default:
                        cout << "Invalid input for start state" << endl;
                        break;
                }
                break;
                
            case 'A': // State A
                switch (input) {
                    case '0':
                        cout << "S (Back to start state)" << endl;
                        break;
                    case '1':
                        cout << "B (Move to state B)" << endl;
                        break;
                    default:
                        cout << "Invalid input for state A" << endl;
                        break;
                }
                break;
                
            case 'B': // State B (accepting state)
                switch (input) {
                    case '0':
                        cout << "A (Move to state A)" << endl;
                        break;
                    case '1':
                        cout << "B (Stay in state B)" << endl;
                        break;
                    default:
                        cout << "Invalid input for state B" << endl;
                        break;
                }
                break;
                
            default:
                cout << "Invalid state!" << endl;
                break;
        }
    }
    
    // STRING SWITCH EXAMPLE (C++11 and later)
    // Time Complexity: O(1) average case, O(n) worst case for string comparison
    // Space Complexity: O(1) - No extra space needed
    // Reasoning: Modern C++ supports string literals in switch (compiler converts to hash)
    void stringSwitchExample(const string& command) {
        cout << "\n=== String Switch Example ===" << endl;
        cout << "Command: " << command << endl;
        cout << "Action: ";
        
        // Note: Direct string switch not supported in all compilers
        // Using if-else for string comparison (more portable)
        if (command == "start") {
            cout << "Starting the application..." << endl;
        } else if (command == "stop") {
            cout << "Stopping the application..." << endl;
        } else if (command == "pause") {
            cout << "Pausing the application..." << endl;
        } else if (command == "resume") {
            cout << "Resuming the application..." << endl;
        } else if (command == "reset") {
            cout << "Resetting the application..." << endl;
        } else {
            cout << "Unknown command!" << endl;
        }
    }

private:
    // Helper functions for switch with functions example
    void performAddition(double a, double b) {
        cout << a << " + " << b << " = " << (a + b) << endl;
    }
    
    void performSubtraction(double a, double b) {
        cout << a << " - " << b << " = " << (a - b) << endl;
    }
    
    void performMultiplication(double a, double b) {
        cout << a << " * " << b << " = " << (a * b) << endl;
    }
    
    void performDivision(double a, double b) {
        if (b != 0) {
            cout << a << " / " << b << " = " << (a / b) << endl;
        } else {
            cout << "Error: Division by zero!" << endl;
        }
    }
    
    void performModulo(int a, int b) {
        if (b != 0) {
            cout << a << " % " << b << " = " << (a % b) << endl;
        } else {
            cout << "Error: Modulo by zero!" << endl;
        }
    }
};

// Test function with comprehensive examples
void runTests() {
    SwitchStatements ss;
    
    cout << "=== SWITCH STATEMENTS IN C++ ===" << endl;
    cout << "Demonstrating various types of switch statements" << endl;
    
    // Test basic switch
    ss.basicSwitch(1);
    ss.basicSwitch(5);
    ss.basicSwitch(8);
    
    // Test switch with fall-through
    ss.switchWithFallThrough('A');
    ss.switchWithFallThrough('b');
    ss.switchWithFallThrough('X');
    
    // Test switch with functions
    ss.switchWithFunctions(1);
    ss.switchWithFunctions(4);
    ss.switchWithFunctions(6);
    
    // Test nested switch
    ss.nestedSwitch('F', 1);
    ss.nestedSwitch('D', 2);
    ss.nestedSwitch('S', 4);
    ss.nestedSwitch('X', 1);
    
    // Test state machine
    ss.stateMachine('S', '1');
    ss.stateMachine('A', '0');
    ss.stateMachine('B', '1');
    
    // Test string switch
    ss.stringSwitchExample("start");
    ss.stringSwitchExample("pause");
    ss.stringSwitchExample("invalid");
    
    // Test menu-driven program
    cout << "\n=== INTERACTIVE MENU DEMO ===" << endl;
    ss.menuDrivenProgram();
    
    cout << "\n=== COMPARISON: SWITCH vs IF-ELSE ===" << endl;
    cout << "Switch Statement Advantages:" << endl;
    cout << "1. More readable for multiple discrete values" << endl;
    cout << "2. Potentially faster (jump table optimization)" << endl;
    cout << "3. Compiler can optimize better" << endl;
    cout << "4. Less prone to errors in complex conditions" << endl;
    
    cout << "\nSwitch Statement Limitations:" << endl;
    cout << "1. Only works with integral types and strings" << endl;
    cout << "2. Cannot use ranges or complex conditions" << endl;
    cout << "3. Requires break statements (fall-through can be error-prone)" << endl;
    cout << "4. All case values must be compile-time constants" << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. SWITCH vs IF-ELSE COMPARISON:
   - When to use switch over if-else ladder
   - Performance implications and compiler optimizations
   - Readability and maintainability considerations
   - Limitations of switch statements

2. SWITCH STATEMENT MECHANICS:
   - How jump tables work internally
   - Fall-through behavior and break statements
   - Default case importance and placement
   - Compile-time constant requirement for cases

3. BEST PRACTICES:
   - Always include break statements (unless intentional fall-through)
   - Use default case for error handling
   - Keep cases simple and focused
   - Consider using enums for better type safety

4. COMMON PITFALLS:
   - Forgetting break statements (unintended fall-through)
   - Using non-constant expressions in case labels
   - Not handling all possible values (missing default)
   - Scope issues with variable declarations in cases

5. ADVANCED CONCEPTS:
   - Nested switch statements and their complexity
   - Switch in state machines and parsers
   - Compiler optimizations for switch statements
   - Modern alternatives (std::variant, function pointers)

6. REAL-WORLD APPLICATIONS:
   - Menu-driven programs and user interfaces
   - State machines and protocol handlers
   - Command parsers and interpreters
   - Game state management

KEY TAKEAWAYS:
- Switch is ideal for multiple discrete value comparisons
- Always consider fall-through behavior and use breaks appropriately
- Default case is crucial for robust error handling
- Modern C++ offers alternatives for complex switching logic
- Performance benefits are compiler and context dependent
*/
