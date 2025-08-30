#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: While Loops in C++
TakeUForward: https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/

CONCEPT:
While loops are fundamental control structures that execute a block of code repeatedly as long as
a specified condition remains true. They are particularly useful when the number of iterations
is not known beforehand and depends on dynamic conditions during runtime.

WHILE LOOP TYPES:
1. while loop: Condition checked before each iteration
2. do-while loop: Condition checked after each iteration (executes at least once)
3. Infinite while loops: Loops with always-true conditions
4. Nested while loops: While loops inside other while loops

APPROACHES:
1. Basic while loop: Condition-based iteration - O(n) where n depends on condition
2. do-while loop: At least one execution guaranteed - O(n) where n depends on condition
3. Input validation loops: Continue until valid input - O(k) where k is attempts
4. Menu-driven loops: User interaction loops - O(m) where m is menu selections
*/

class WhileLoops {
public:
    // APPROACH 1: Basic While Loop
    // Time Complexity: O(n) where n is the number of iterations until condition becomes false
    // Space Complexity: O(1) - Only loop variables
    // Reasoning: Condition is evaluated before each iteration, may not execute at all
    void basicWhileLoop() {
        cout << "\n=== Basic While Loop Example ===" << endl;
        
        // Simple counting with while loop
        cout << "Counting from 1 to 10 using while loop:" << endl;
        int i = 1;
        while (i <= 10) {
            cout << i << " ";
            i++;
        }
        cout << endl;
        
        // Countdown example
        cout << "Countdown from 5 to 1:" << endl;
        int countdown = 5;
        while (countdown > 0) {
            cout << countdown << " ";
            countdown--;
        }
        cout << "Blast off!" << endl;
        
        // Sum calculation
        cout << "Sum of numbers from 1 to 100:" << endl;
        int sum = 0;
        int num = 1;
        while (num <= 100) {
            sum += num;
            num++;
        }
        cout << "Sum = " << sum << endl;
        
        // Power calculation
        cout << "Powers of 2 up to 1000:" << endl;
        int power = 1;
        while (power <= 1000) {
            cout << power << " ";
            power *= 2;
        }
        cout << endl;
    }
    
    // APPROACH 2: Do-While Loop
    // Time Complexity: O(n) where n is the number of iterations
    // Space Complexity: O(1) - Only loop variables
    // Reasoning: Body executes at least once, then condition is checked
    void doWhileLoop() {
        cout << "\n=== Do-While Loop Example ===" << endl;
        
        // Basic do-while demonstration
        cout << "Do-while loop (executes at least once):" << endl;
        int i = 1;
        do {
            cout << "Iteration: " << i << endl;
            i++;
        } while (i <= 3);
        
        // Comparison: while vs do-while with false condition
        cout << "\nComparison with false initial condition:" << endl;
        
        // While loop with false condition
        cout << "While loop with false condition: ";
        int j = 10;
        while (j < 5) {
            cout << "This won't print ";
            j++;
        }
        cout << "(No output)" << endl;
        
        // Do-while loop with false condition
        cout << "Do-while loop with false condition: ";
        int k = 10;
        do {
            cout << "This prints once ";
            k++;
        } while (k < 5);
        cout << endl;
        
        // Menu simulation using do-while
        cout << "\nMenu simulation (automatic demo):" << endl;
        int choice = 0;
        int menuCount = 0;
        do {
            menuCount++;
            cout << "Menu iteration " << menuCount << endl;
            cout << "1. Option A" << endl;
            cout << "2. Option B" << endl;
            cout << "3. Exit" << endl;
            
            // Simulate user choice
            if (menuCount == 1) choice = 1;
            else if (menuCount == 2) choice = 2;
            else choice = 3;
            
            cout << "Selected: " << choice << endl;
            
            switch (choice) {
                case 1:
                    cout << "Executing Option A" << endl;
                    break;
                case 2:
                    cout << "Executing Option B" << endl;
                    break;
                case 3:
                    cout << "Exiting..." << endl;
                    break;
                default:
                    cout << "Invalid choice" << endl;
                    break;
            }
            cout << endl;
        } while (choice != 3 && menuCount < 5); // Safety limit for demo
    }
    
    // APPROACH 3: Input Validation with While Loops
    // Time Complexity: O(k) where k is the number of invalid attempts
    // Space Complexity: O(1) - Only validation variables
    // Reasoning: Continues until valid input is provided
    void inputValidationLoop() {
        cout << "\n=== Input Validation Loop Example ===" << endl;
        
        // Simulate input validation (using predefined inputs for demo)
        vector<int> simulatedInputs = {-5, 0, 150, 75}; // Invalid, invalid, invalid, valid
        int inputIndex = 0;
        
        cout << "Enter a number between 1 and 100:" << endl;
        int number;
        bool validInput = false;
        
        while (!validInput) {
            // Simulate user input
            number = simulatedInputs[inputIndex++];
            cout << "Input: " << number << endl;
            
            if (number >= 1 && number <= 100) {
                validInput = true;
                cout << "Valid input received: " << number << endl;
            } else {
                cout << "Invalid input! Please enter a number between 1 and 100." << endl;
            }
        }
        
        // Password validation simulation
        cout << "\nPassword validation simulation:" << endl;
        vector<string> passwords = {"123", "password", "MySecure123!"};
        int passIndex = 0;
        
        string password;
        bool validPassword = false;
        int attempts = 0;
        const int maxAttempts = 3;
        
        while (!validPassword && attempts < maxAttempts) {
            attempts++;
            password = passwords[passIndex++];
            cout << "Attempt " << attempts << " - Password: " << password << endl;
            
            // Simple password validation
            bool hasUpper = false, hasLower = false, hasDigit = false;
            for (char c : password) {
                if (isupper(c)) hasUpper = true;
                if (islower(c)) hasLower = true;
                if (isdigit(c)) hasDigit = true;
            }
            
            if (password.length() >= 8 && hasUpper && hasLower && hasDigit) {
                validPassword = true;
                cout << "Password accepted!" << endl;
            } else {
                cout << "Password must be at least 8 characters with uppercase, lowercase, and digit." << endl;
            }
        }
        
        if (!validPassword) {
            cout << "Maximum attempts exceeded. Access denied." << endl;
        }
    }
    
    // APPROACH 4: Mathematical Algorithms with While Loops
    // Time Complexity: Varies based on algorithm (O(log n) for many mathematical operations)
    // Space Complexity: O(1) - Only calculation variables
    // Reasoning: Many mathematical algorithms naturally use while loops for convergence
    void mathematicalAlgorithms() {
        cout << "\n=== Mathematical Algorithms with While Loops ===" << endl;
        
        // Euclidean algorithm for GCD
        cout << "GCD calculation using Euclidean algorithm:" << endl;
        int a = 48, b = 18;
        int originalA = a, originalB = b;
        
        cout << "Finding GCD of " << originalA << " and " << originalB << endl;
        while (b != 0) {
            cout << "GCD(" << a << ", " << b << ") -> ";
            int temp = b;
            b = a % b;
            a = temp;
            cout << "GCD(" << a << ", " << b << ")" << endl;
        }
        cout << "GCD = " << a << endl;
        
        // Digital root calculation
        cout << "\nDigital root calculation:" << endl;
        int number = 9875;
        cout << "Finding digital root of " << number << endl;
        
        while (number >= 10) {
            int sum = 0;
            int temp = number;
            cout << "Current number: " << number << " -> ";
            
            while (temp > 0) {
                sum += temp % 10;
                temp /= 10;
            }
            
            number = sum;
            cout << "Sum of digits: " << number << endl;
        }
        cout << "Digital root: " << number << endl;
        
        // Collatz conjecture
        cout << "\nCollatz conjecture sequence:" << endl;
        int collatz = 13;
        int steps = 0;
        cout << "Starting with " << collatz << ": ";
        cout << collatz << " ";
        
        while (collatz != 1) {
            if (collatz % 2 == 0) {
                collatz /= 2;
            } else {
                collatz = 3 * collatz + 1;
            }
            cout << collatz << " ";
            steps++;
            
            // Safety limit for demonstration
            if (steps > 20) {
                cout << "... (truncated)";
                break;
            }
        }
        cout << "\nSteps taken: " << steps << endl;
        
        // Square root approximation using Newton's method
        cout << "\nSquare root approximation using Newton's method:" << endl;
        double x = 25.0;
        double guess = x / 2.0;
        double epsilon = 0.0001;
        int iterations = 0;
        
        cout << "Finding square root of " << x << endl;
        cout << "Initial guess: " << guess << endl;
        
        while (abs(guess * guess - x) > epsilon) {
            guess = (guess + x / guess) / 2.0;
            iterations++;
            cout << "Iteration " << iterations << ": " << guess << endl;
            
            if (iterations > 10) break; // Safety limit
        }
        cout << "Approximate square root: " << guess << endl;
        cout << "Actual square root: " << sqrt(x) << endl;
    }
    
    // APPROACH 5: String Processing with While Loops
    // Time Complexity: O(n) where n is the length of string or processing requirement
    // Space Complexity: O(1) to O(n) based on processing needs
    // Reasoning: String processing often requires character-by-character examination
    void stringProcessing() {
        cout << "\n=== String Processing with While Loops ===" << endl;
        
        // Character counting
        string text = "Hello World! How are you today?";
        cout << "Text: \"" << text << "\"" << endl;
        
        int i = 0;
        int vowels = 0, consonants = 0, digits = 0, spaces = 0, special = 0;
        
        while (i < text.length()) {
            char c = tolower(text[i]);
            
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                vowels++;
            } else if (isalpha(c)) {
                consonants++;
            } else if (isdigit(c)) {
                digits++;
            } else if (c == ' ') {
                spaces++;
            } else {
                special++;
            }
            
            i++;
        }
        
        cout << "Character analysis:" << endl;
        cout << "Vowels: " << vowels << endl;
        cout << "Consonants: " << consonants << endl;
        cout << "Digits: " << digits << endl;
        cout << "Spaces: " << spaces << endl;
        cout << "Special characters: " << special << endl;
        
        // Word extraction
        cout << "\nWord extraction:" << endl;
        string sentence = "The quick brown fox jumps";
        i = 0;
        int wordCount = 0;
        
        while (i < sentence.length()) {
            // Skip spaces
            while (i < sentence.length() && sentence[i] == ' ') {
                i++;
            }
            
            if (i < sentence.length()) {
                wordCount++;
                cout << "Word " << wordCount << ": ";
                
                // Extract word
                while (i < sentence.length() && sentence[i] != ' ') {
                    cout << sentence[i];
                    i++;
                }
                cout << endl;
            }
        }
        
        // Palindrome checking
        cout << "\nPalindrome checking:" << endl;
        vector<string> testStrings = {"racecar", "hello", "madam", "programming"};
        
        for (const string& str : testStrings) {
            int left = 0;
            int right = str.length() - 1;
            bool isPalindrome = true;
            
            while (left < right) {
                if (tolower(str[left]) != tolower(str[right])) {
                    isPalindrome = false;
                    break;
                }
                left++;
                right--;
            }
            
            cout << "\"" << str << "\" is " << (isPalindrome ? "" : "not ") << "a palindrome" << endl;
        }
    }
    
    // APPROACH 6: Nested While Loops
    // Time Complexity: O(n*m) where n and m are the iteration counts of outer and inner loops
    // Space Complexity: O(1) - Only loop variables
    // Reasoning: Multiple levels of condition-based iteration
    void nestedWhileLoops() {
        cout << "\n=== Nested While Loops Example ===" << endl;
        
        // Pattern printing with nested while loops
        cout << "Right triangle pattern:" << endl;
        int row = 1;
        while (row <= 5) {
            int col = 1;
            while (col <= row) {
                cout << "* ";
                col++;
            }
            cout << endl;
            row++;
        }
        
        // Number pyramid
        cout << "\nNumber pyramid:" << endl;
        row = 1;
        while (row <= 4) {
            // Print spaces
            int spaces = 4 - row;
            while (spaces > 0) {
                cout << " ";
                spaces--;
            }
            
            // Print numbers
            int num = 1;
            while (num <= row) {
                cout << num << " ";
                num++;
            }
            
            cout << endl;
            row++;
        }
        
        // Matrix operations
        cout << "\nMatrix multiplication (2x2 matrices):" << endl;
        int matA[2][2] = {{1, 2}, {3, 4}};
        int matB[2][2] = {{5, 6}, {7, 8}};
        int result[2][2] = {{0, 0}, {0, 0}};
        
        cout << "Matrix A:" << endl;
        int i = 0;
        while (i < 2) {
            int j = 0;
            while (j < 2) {
                cout << matA[i][j] << " ";
                j++;
            }
            cout << endl;
            i++;
        }
        
        cout << "Matrix B:" << endl;
        i = 0;
        while (i < 2) {
            int j = 0;
            while (j < 2) {
                cout << matB[i][j] << " ";
                j++;
            }
            cout << endl;
            i++;
        }
        
        // Matrix multiplication
        i = 0;
        while (i < 2) {
            int j = 0;
            while (j < 2) {
                int k = 0;
                while (k < 2) {
                    result[i][j] += matA[i][k] * matB[k][j];
                    k++;
                }
                j++;
            }
            i++;
        }
        
        cout << "Result (A × B):" << endl;
        i = 0;
        while (i < 2) {
            int j = 0;
            while (j < 2) {
                cout << result[i][j] << " ";
                j++;
            }
            cout << endl;
            i++;
        }
    }
    
    // APPROACH 7: Advanced While Loop Applications
    // Time Complexity: Varies based on application
    // Space Complexity: Varies based on data structures used
    // Reasoning: Real-world applications often require flexible iteration patterns
    void advancedApplications() {
        cout << "\n=== Advanced While Loop Applications ===" << endl;
        
        // Binary search implementation
        cout << "Binary search implementation:" << endl;
        vector<int> sortedArray = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
        int target = 7;
        
        cout << "Array: ";
        for (int x : sortedArray) {
            cout << x << " ";
        }
        cout << endl;
        cout << "Searching for: " << target << endl;
        
        int left = 0, right = sortedArray.size() - 1;
        int position = -1;
        int iterations = 0;
        
        while (left <= right) {
            iterations++;
            int mid = left + (right - left) / 2;
            cout << "Iteration " << iterations << ": left=" << left << ", right=" << right << ", mid=" << mid << " (value=" << sortedArray[mid] << ")" << endl;
            
            if (sortedArray[mid] == target) {
                position = mid;
                break;
            } else if (sortedArray[mid] < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        
        if (position != -1) {
            cout << "Found " << target << " at index " << position << " in " << iterations << " iterations" << endl;
        } else {
            cout << "Element not found" << endl;
        }
        
        // Linked list simulation
        cout << "\nLinked list traversal simulation:" << endl;
        struct Node {
            int data;
            Node* next;
            Node(int val) : data(val), next(nullptr) {}
        };
        
        // Create a simple linked list: 10 -> 20 -> 30 -> 40 -> NULL
        Node* head = new Node(10);
        head->next = new Node(20);
        head->next->next = new Node(30);
        head->next->next->next = new Node(40);
        
        cout << "Linked list: ";
        Node* current = head;
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << " -> NULL" << endl;
        
        // Calculate sum
        int sum = 0;
        current = head;
        while (current != nullptr) {
            sum += current->data;
            current = current->next;
        }
        cout << "Sum of all nodes: " << sum << endl;
        
        // Clean up memory
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// Test function with comprehensive examples
void runTests() {
    WhileLoops wl;
    
    cout << "=== WHILE LOOPS IN C++ ===" << endl;
    cout << "Comprehensive guide to while and do-while loops" << endl;
    
    // Test basic while loops
    wl.basicWhileLoop();
    
    // Test do-while loops
    wl.doWhileLoop();
    
    // Test input validation
    wl.inputValidationLoop();
    
    // Test mathematical algorithms
    wl.mathematicalAlgorithms();
    
    // Test string processing
    wl.stringProcessing();
    
    // Test nested while loops
    wl.nestedWhileLoops();
    
    // Test advanced applications
    wl.advancedApplications();
    
    cout << "\n=== INTERACTIVE SECTION ===" << endl;
    cout << "Enter a positive integer to see its factorial: ";
    int n;
    cin >> n;
    
    if (n >= 0) {
        long long factorial = 1;
        int i = 1;
        while (i <= n) {
            factorial *= i;
            i++;
        }
        cout << n << "! = " << factorial << endl;
    } else {
        cout << "Factorial is not defined for negative numbers." << endl;
    }
    
    cout << "\nEnter a number to reverse its digits: ";
    int number;
    cin >> number;
    
    int reversed = 0;
    int temp = abs(number);
    while (temp > 0) {
        reversed = reversed * 10 + temp % 10;
        temp /= 10;
    }
    
    if (number < 0) reversed = -reversed;
    cout << "Reversed number: " << reversed << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. WHILE vs FOR LOOP COMPARISON:
   - When to use while loops over for loops
   - Condition-based vs counter-based iteration
   - Flexibility in loop control and termination
   - Performance implications and compiler optimizations

2. WHILE vs DO-WHILE:
   - Guaranteed execution in do-while loops
   - Use cases for each type
   - Input validation and menu-driven programs
   - Loop termination and condition placement

3. LOOP CONTROL AND TERMINATION:
   - Proper condition design to avoid infinite loops
   - Break and continue statements in while loops
   - Multiple exit conditions and complex termination logic
   - Loop invariants and correctness

4. COMMON APPLICATIONS:
   - Input validation and error handling
   - Mathematical algorithms and convergence
   - String processing and parsing
   - Data structure traversal (linked lists, trees)

5. BEST PRACTICES:
   - Initialize loop variables properly
   - Ensure loop termination conditions are reachable
   - Avoid modifying loop conditions inside the loop body
   - Use appropriate loop type based on the problem

6. COMMON PITFALLS:
   - Infinite loops due to incorrect conditions
   - Off-by-one errors in condition checking
   - Uninitialized loop variables
   - Modifying loop control variables incorrectly

KEY TAKEAWAYS:
- While loops are ideal for condition-based iteration
- Do-while loops guarantee at least one execution
- Proper condition design is crucial for loop termination
- While loops are excellent for input validation and mathematical algorithms
- Always ensure loop variables are properly initialized and updated
- Consider using while loops when the number of iterations is unknown
*/
