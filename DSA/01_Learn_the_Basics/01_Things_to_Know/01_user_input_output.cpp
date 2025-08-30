#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: User Input / Output
TakeUForward: https://takeuforward.org/c/c-basic-input-output/

CONCEPT:
Basic input/output operations in C++ are fundamental for any programming task.
This covers:
1. Reading different data types from user
2. Outputting formatted data
3. Handling multiple inputs
4. Understanding cin, cout, and their variations

KEY CONCEPTS:
- cin: Input stream object
- cout: Output stream object  
- endl vs '\n': endl flushes buffer, '\n' doesn't
- getline(): For reading strings with spaces
- cin.ignore(): To clear input buffer

APPROACHES:
1. Basic I/O: Simple cin/cout operations
2. Formatted I/O: Using manipulators for formatting
3. String I/O: Handling strings with spaces
4. Multiple data types: Reading mixed input
5. Fast I/O: Optimizations for competitive programming
*/

// APPROACH 1: Basic Input/Output Operations
// Time Complexity: O(1) for each operation
// Space Complexity: O(1)
// Reasoning: Direct I/O operations with standard streams
void basicInputOutput() {
    cout << "=== BASIC INPUT/OUTPUT OPERATIONS ===\n\n";
    
    // Integer input/output
    cout << "Enter an integer: ";
    int num;
    cin >> num;
    cout << "You entered: " << num << "\n\n";
    
    // Float input/output
    cout << "Enter a decimal number: ";
    float decimal;
    cin >> decimal;
    cout << "You entered: " << decimal << "\n\n";
    
    // Character input/output
    cout << "Enter a character: ";
    char ch;
    cin >> ch;
    cout << "You entered: " << ch << "\n\n";
    
    // Multiple inputs in single line
    cout << "Enter three integers separated by spaces: ";
    int a, b, c;
    cin >> a >> b >> c;
    cout << "You entered: " << a << ", " << b << ", " << c << "\n\n";
}

// APPROACH 2: String Input/Output with Spaces
// Time Complexity: O(n) where n is string length
// Space Complexity: O(n) for string storage
// Reasoning: getline() reads entire line including spaces
void stringInputOutput() {
    cout << "=== STRING INPUT/OUTPUT WITH SPACES ===\n\n";
    
    // Clear input buffer from previous operations
    cin.ignore();
    
    // Single word string
    cout << "Enter a single word: ";
    string word;
    cin >> word;
    cout << "Single word: " << word << "\n\n";
    
    // Clear buffer again
    cin.ignore();
    
    // Full line string with spaces
    cout << "Enter a full sentence: ";
    string sentence;
    getline(cin, sentence);
    cout << "Full sentence: " << sentence << "\n\n";
    
    // Multiple string inputs
    cout << "Enter your first name: ";
    string firstName;
    cin >> firstName;
    
    cout << "Enter your last name: ";
    string lastName;
    cin >> lastName;
    
    cout << "Full name: " << firstName << " " << lastName << "\n\n";
}

// APPROACH 3: Formatted Output
// Time Complexity: O(1) for formatting operations
// Space Complexity: O(1)
// Reasoning: Using I/O manipulators for formatting
void formattedOutput() {
    cout << "=== FORMATTED OUTPUT ===\n\n";
    
    double pi = 3.14159265359;
    int number = 42;
    
    // Default output
    cout << "Default: " << pi << "\n";
    
    // Fixed precision
    cout << fixed << setprecision(2);
    cout << "2 decimal places: " << pi << "\n";
    
    cout << setprecision(4);
    cout << "4 decimal places: " << pi << "\n";
    
    // Width and alignment
    cout << "\nFormatted table:\n";
    cout << setw(10) << "Number" << setw(15) << "Square" << setw(15) << "Cube\n";
    cout << string(40, '-') << "\n";
    
    for (int i = 1; i <= 5; i++) {
        cout << setw(10) << i 
             << setw(15) << i * i 
             << setw(15) << i * i * i << "\n";
    }
    cout << "\n";
}

// APPROACH 4: Multiple Data Types Input
// Time Complexity: O(1) per input operation
// Space Complexity: O(1)
// Reasoning: Reading different data types in sequence
void mixedDataInput() {
    cout << "=== MIXED DATA TYPE INPUT ===\n\n";
    
    cout << "Enter student details:\n";
    
    cout << "Name: ";
    cin.ignore(); // Clear any leftover newline
    string name;
    getline(cin, name);
    
    cout << "Age: ";
    int age;
    cin >> age;
    
    cout << "Grade (A/B/C/D/F): ";
    char grade;
    cin >> grade;
    
    cout << "GPA: ";
    double gpa;
    cin >> gpa;
    
    cout << "Is enrolled (1 for yes, 0 for no): ";
    bool enrolled;
    cin >> enrolled;
    
    // Display collected information
    cout << "\n--- Student Information ---\n";
    cout << "Name: " << name << "\n";
    cout << "Age: " << age << " years\n";
    cout << "Grade: " << grade << "\n";
    cout << "GPA: " << fixed << setprecision(2) << gpa << "\n";
    cout << "Enrolled: " << (enrolled ? "Yes" : "No") << "\n\n";
}

// APPROACH 5: Fast I/O for Competitive Programming
// Time Complexity: O(1) for setup, faster I/O operations
// Space Complexity: O(1)
// Reasoning: Optimizations to speed up I/O operations
void fastIO() {
    cout << "=== FAST I/O TECHNIQUES ===\n\n";
    
    // Fast I/O setup (commonly used in competitive programming)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    cout << "Fast I/O enabled!\n";
    cout << "This speeds up cin/cout operations significantly.\n\n";
    
    // Demonstration with multiple inputs
    cout << "Enter 5 integers: ";
    vector<int> numbers(5);
    
    auto start = chrono::high_resolution_clock::now();
    
    for (int i = 0; i < 5; i++) {
        cin >> numbers[i];
    }
    
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Numbers entered: ";
    for (int num : numbers) {
        cout << num << " ";
    }
    cout << "\nTime taken: " << duration.count() << " microseconds\n\n";
}

// APPROACH 6: File Input/Output
// Time Complexity: O(n) where n is file size
// Space Complexity: O(n) for file content
// Reasoning: Reading from and writing to files
void fileInputOutput() {
    cout << "=== FILE INPUT/OUTPUT ===\n\n";
    
    // Writing to file
    ofstream outFile("sample_output.txt");
    if (outFile.is_open()) {
        outFile << "Hello, File I/O!\n";
        outFile << "This is written from C++ program.\n";
        outFile << "Numbers: ";
        for (int i = 1; i <= 5; i++) {
            outFile << i << " ";
        }
        outFile << "\n";
        outFile.close();
        cout << "Data written to 'sample_output.txt'\n";
    } else {
        cout << "Error: Could not create output file\n";
    }
    
    // Reading from file
    ifstream inFile("sample_output.txt");
    if (inFile.is_open()) {
        cout << "\nReading from file:\n";
        cout << "--- File Content ---\n";
        
        string line;
        while (getline(inFile, line)) {
            cout << line << "\n";
        }
        inFile.close();
        cout << "--- End of File ---\n\n";
    } else {
        cout << "Error: Could not read input file\n";
    }
}

// Interactive demonstration function
void interactiveDemo() {
    cout << "=== INTERACTIVE I/O DEMONSTRATION ===\n\n";
    
    cout << "Let's create a simple calculator!\n";
    cout << "Enter two numbers and an operation (+, -, *, /)\n\n";
    
    cout << "First number: ";
    double num1;
    cin >> num1;
    
    cout << "Second number: ";
    double num2;
    cin >> num2;
    
    cout << "Operation (+, -, *, /): ";
    char op;
    cin >> op;
    
    double result;
    bool validOp = true;
    
    switch (op) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            if (num2 != 0) {
                result = num1 / num2;
            } else {
                cout << "Error: Division by zero!\n";
                validOp = false;
            }
            break;
        default:
            cout << "Error: Invalid operation!\n";
            validOp = false;
    }
    
    if (validOp) {
        cout << "\nResult: " << num1 << " " << op << " " << num2 
             << " = " << fixed << setprecision(2) << result << "\n\n";
    }
}

// Test function with comprehensive examples
void runTests() {
    cout << "=== C++ INPUT/OUTPUT COMPREHENSIVE GUIDE ===\n\n";
    
    cout << "This program demonstrates various I/O techniques in C++\n";
    cout << "Follow the prompts to see different I/O methods in action.\n\n";
    
    // Test different I/O approaches
    basicInputOutput();
    stringInputOutput();
    formattedOutput();
    mixedDataInput();
    fastIO();
    fileInputOutput();
    interactiveDemo();
}

// Educational examples for common I/O patterns
void educationalExamples() {
    cout << "=== EDUCATIONAL I/O EXAMPLES ===\n\n";
    
    // Example 1: Reading array
    cout << "Example 1: Reading an array\n";
    cout << "Enter array size: ";
    int n;
    cin >> n;
    
    vector<int> arr(n);
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    cout << "Array elements: ";
    for (int x : arr) {
        cout << x << " ";
    }
    cout << "\n\n";
    
    // Example 2: Reading until EOF or specific condition
    cout << "Example 2: Reading until -1 is entered\n";
    cout << "Enter numbers (-1 to stop): ";
    vector<int> numbers;
    int num;
    
    while (cin >> num && num != -1) {
        numbers.push_back(num);
    }
    
    cout << "Numbers entered: ";
    for (int x : numbers) {
        cout << x << " ";
    }
    cout << "\nCount: " << numbers.size() << "\n\n";
    
    // Example 3: Reading matrix
    cout << "Example 3: Reading a matrix\n";
    cout << "Enter matrix dimensions (rows cols): ";
    int rows, cols;
    cin >> rows >> cols;
    
    vector<vector<int>> matrix(rows, vector<int>(cols));
    cout << "Enter matrix elements:\n";
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }
    
    cout << "Matrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(4) << matrix[i][j];
        }
        cout << "\n";
    }
    cout << "\n";
}

int main() {
    // Enable better formatting
    cout << fixed << setprecision(2);
    
    runTests();
    educationalExamples();
    
    cout << "=== SUMMARY OF I/O CONCEPTS ===\n\n";
    cout << "1. cin/cout: Basic input/output streams\n";
    cout << "2. getline(): Reading strings with spaces\n";
    cout << "3. cin.ignore(): Clearing input buffer\n";
    cout << "4. Manipulators: setw(), setprecision(), fixed\n";
    cout << "5. Fast I/O: sync_with_stdio(false), cin.tie(NULL)\n";
    cout << "6. File I/O: ifstream, ofstream\n";
    cout << "7. Mixed data types: Proper sequencing of inputs\n\n";
    
    cout << "Practice these concepts to master C++ I/O operations!\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. BASIC I/O CONCEPTS:
   - cin: Input stream, reads formatted data
   - cout: Output stream, writes formatted data
   - Buffer management and when to flush

2. COMMON PITFALLS:
   - Mixing cin >> and getline() without cin.ignore()
   - Not handling input validation
   - Buffer overflow with large inputs

3. PERFORMANCE CONSIDERATIONS:
   - Fast I/O techniques for competitive programming
   - When to use '\n' vs endl
   - Buffering strategies

4. STRING HANDLING:
   - cin >> vs getline() for strings
   - Handling whitespace in input
   - String parsing techniques

5. FORMATTING:
   - I/O manipulators (setw, setprecision, fixed)
   - Custom formatting for different data types
   - Alignment and padding

6. ERROR HANDLING:
   - Checking stream states (good(), fail(), eof())
   - Input validation techniques
   - Graceful error recovery

7. FILE I/O:
   - Opening and closing files properly
   - Error checking for file operations
   - Binary vs text mode

8. REAL-WORLD APPLICATIONS:
   - Reading configuration files
   - Processing CSV data
   - Interactive user interfaces
   - Data logging and reporting

9. BEST PRACTICES:
   - Always validate input
   - Use appropriate data types
   - Handle edge cases (empty input, large numbers)
   - Clear and informative prompts

10. ADVANCED TOPICS:
    - Stream redirection
    - Custom stream manipulators
    - Locale-specific formatting
    - Unicode and wide character support
*/
