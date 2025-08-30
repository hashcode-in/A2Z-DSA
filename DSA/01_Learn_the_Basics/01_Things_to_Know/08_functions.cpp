#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Functions in C++
TakeUForward: https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/

CONCEPT:
Functions are fundamental building blocks in C++ that allow code reusability, modularity, and
better organization. They encapsulate a specific task and can be called multiple times with
different parameters. Understanding functions is crucial for writing maintainable and efficient code.

FUNCTION TYPES:
1. Built-in functions: Provided by C++ standard library
2. User-defined functions: Created by programmers
3. Inline functions: Expanded at compile time for performance
4. Recursive functions: Functions that call themselves
5. Function overloading: Multiple functions with same name but different parameters

APPROACHES:
1. Basic functions: Simple input-output operations - O(1) to O(n) based on logic
2. Pass by value vs reference: Different parameter passing mechanisms
3. Function overloading: Multiple function signatures - O(1) selection at compile time
4. Recursive functions: Self-calling functions - O(n) to O(2^n) based on recursion depth
*/

class Functions {
public:
    // APPROACH 1: Basic Function Definitions
    // Time Complexity: O(1) for simple operations
    // Space Complexity: O(1) - Only local variables
    // Reasoning: Simple function calls with basic operations
    void basicFunctions() {
        cout << "\n=== Basic Functions Example ===" << endl;
        
        // Function calls with different parameters
        cout << "Addition: " << add(5, 3) << endl;
        cout << "Subtraction: " << subtract(10, 4) << endl;
        cout << "Multiplication: " << multiply(7, 6) << endl;
        cout << "Division: " << divide(15.0, 3.0) << endl;
        
        // Void functions (no return value)
        printMessage("Hello from function!");
        printSeparator();
        
        // Functions with multiple parameters
        cout << "Maximum of 3 numbers: " << findMax(15, 8, 23) << endl;
        cout << "Average of 3 numbers: " << calculateAverage(10, 20, 30) << endl;
        
        // Boolean functions
        cout << "Is 17 prime? " << (isPrime(17) ? "Yes" : "No") << endl;
        cout << "Is 15 even? " << (isEven(15) ? "Yes" : "No") << endl;
    }
    
    // APPROACH 2: Pass by Value vs Pass by Reference
    // Time Complexity: O(1) for parameter passing, O(n) for array operations
    // Space Complexity: O(1) for references, O(n) for value copies
    // Reasoning: Different memory and performance implications
    void passByValueVsReference() {
        cout << "\n=== Pass by Value vs Reference Example ===" << endl;
        
        // Pass by value demonstration
        int original = 10;
        cout << "Original value before pass by value: " << original << endl;
        modifyByValue(original);
        cout << "Original value after pass by value: " << original << endl;
        
        // Pass by reference demonstration
        cout << "Original value before pass by reference: " << original << endl;
        modifyByReference(original);
        cout << "Original value after pass by reference: " << original << endl;
        
        // Array passing (always by reference)
        int arr[] = {1, 2, 3, 4, 5};
        int size = 5;
        
        cout << "Array before modification: ";
        printArray(arr, size);
        
        doubleArrayElements(arr, size);
        cout << "Array after doubling elements: ";
        printArray(arr, size);
        
        // Const reference for read-only access
        vector<int> vec = {10, 20, 30, 40, 50};
        cout << "Vector sum: " << calculateSum(vec) << endl;
        cout << "Vector maximum: " << findMaxInVector(vec) << endl;
    }
    
    // APPROACH 3: Function Overloading
    // Time Complexity: O(1) - Compile-time resolution
    // Space Complexity: O(1) - No runtime overhead
    // Reasoning: Compiler selects appropriate function based on parameters
    void functionOverloading() {
        cout << "\n=== Function Overloading Example ===" << endl;
        
        // Overloaded functions with different parameter types
        cout << "Area of square (side=5): " << calculateArea(5) << endl;
        cout << "Area of rectangle (l=4, w=6): " << calculateArea(4, 6) << endl;
        cout << "Area of circle (radius=3.5): " << calculateArea(3.5) << endl;
        cout << "Area of triangle (base=8, height=6): " << calculateArea(8.0, 6.0, true) << endl;
        
        // Overloaded print functions
        printValue(42);
        printValue(3.14159);
        printValue("Hello World");
        printValue('A');
        
        // Overloaded max functions
        cout << "Max of two integers: " << getMax(15, 23) << endl;
        cout << "Max of two doubles: " << getMax(15.7, 23.2) << endl;
        cout << "Max of three integers: " << getMax(15, 23, 8) << endl;
    }
    
    // APPROACH 4: Recursive Functions
    // Time Complexity: Varies (O(n) to O(2^n) based on recursion)
    // Space Complexity: O(n) for recursion stack
    // Reasoning: Function calls itself with modified parameters
    void recursiveFunctions() {
        cout << "\n=== Recursive Functions Example ===" << endl;
        
        // Factorial calculation
        int n = 5;
        cout << "Factorial of " << n << ": " << factorial(n) << endl;
        
        // Fibonacci sequence
        cout << "Fibonacci sequence (first 10 terms): ";
        for (int i = 0; i < 10; i++) {
            cout << fibonacci(i) << " ";
        }
        cout << endl;
        
        // Power calculation
        int base = 2, exponent = 8;
        cout << base << "^" << exponent << " = " << power(base, exponent) << endl;
        
        // Sum of digits
        int number = 12345;
        cout << "Sum of digits of " << number << ": " << sumOfDigits(number) << endl;
        
        // Binary representation
        cout << "Binary representation of 13: ";
        printBinary(13);
        cout << endl;
        
        // Tower of Hanoi
        cout << "\nTower of Hanoi solution for 3 disks:" << endl;
        towerOfHanoi(3, 'A', 'C', 'B');
    }
    
    // APPROACH 5: Advanced Function Concepts
    // Time Complexity: Varies based on function complexity
    // Space Complexity: Varies based on data structures used
    // Reasoning: Advanced features like default parameters, inline functions
    void advancedFunctionConcepts() {
        cout << "\n=== Advanced Function Concepts Example ===" << endl;
        
        // Default parameters
        cout << "Default parameters demonstration:" << endl;
        cout << "Power with default exponent: " << powerWithDefault(5) << endl;
        cout << "Power with custom exponent: " << powerWithDefault(5, 3) << endl;
        
        // Function with default values
        printInfo("John");
        printInfo("Alice", 25);
        printInfo("Bob", 30, "Engineer");
        
        // Inline function demonstration
        cout << "Inline function results:" << endl;
        cout << "Square of 7: " << square(7) << endl;
        cout << "Cube of 4: " << cube(4) << endl;
        
        // Function returning multiple values using references
        int a = 15, b = 25;
        int sum, product;
        calculateSumAndProduct(a, b, sum, product);
        cout << "Sum and product of " << a << " and " << b << ": " << sum << ", " << product << endl;
        
        // Function with variable arguments simulation
        cout << "Average calculations:" << endl;
        cout << "Average of 2 numbers: " << calculateVariableAverage(2, 10.0, 20.0) << endl;
        cout << "Average of 4 numbers: " << calculateVariableAverage(4, 5.0, 10.0, 15.0, 20.0) << endl;
    }
    
    // APPROACH 6: Function Pointers and Lambda Functions
    // Time Complexity: O(1) for function pointer operations
    // Space Complexity: O(1) - Only pointer storage
    // Reasoning: Advanced function handling and callback mechanisms
    void functionPointersAndLambdas() {
        cout << "\n=== Function Pointers and Lambda Functions Example ===" << endl;
        
        // Function pointers
        cout << "Function pointers demonstration:" << endl;
        int (*operation)(int, int);
        
        operation = add;
        cout << "Using function pointer for addition: " << operation(8, 5) << endl;
        
        operation = multiply;
        cout << "Using function pointer for multiplication: " << operation(8, 5) << endl;
        
        // Array of function pointers
        int (*operations[])(int, int) = {add, subtract, multiply};
        string operationNames[] = {"Addition", "Subtraction", "Multiplication"};
        
        for (int i = 0; i < 3; i++) {
            cout << operationNames[i] << " of 12 and 4: " << operations[i](12, 4) << endl;
        }
        
        // Lambda functions (C++11)
        cout << "\nLambda functions demonstration:" << endl;
        
        // Simple lambda
        auto simpleAdd = [](int x, int y) { return x + y; };
        cout << "Lambda addition: " << simpleAdd(10, 15) << endl;
        
        // Lambda with capture
        int multiplier = 3;
        auto multiplyBy = [multiplier](int x) { return x * multiplier; };
        cout << "Lambda with capture: " << multiplyBy(7) << endl;
        
        // Lambda for array processing
        vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        
        // Count even numbers using lambda
        int evenCount = count_if(numbers.begin(), numbers.end(), [](int n) { return n % 2 == 0; });
        cout << "Even numbers count: " << evenCount << endl;
        
        // Transform array using lambda
        vector<int> squares(numbers.size());
        transform(numbers.begin(), numbers.end(), squares.begin(), [](int n) { return n * n; });
        
        cout << "Original numbers: ";
        for (int n : numbers) cout << n << " ";
        cout << endl;
        
        cout << "Squared numbers: ";
        for (int n : squares) cout << n << " ";
        cout << endl;
    }

private:
    // Basic arithmetic functions
    int add(int a, int b) {
        return a + b;
    }
    
    int subtract(int a, int b) {
        return a - b;
    }
    
    int multiply(int a, int b) {
        return a * b;
    }
    
    double divide(double a, double b) {
        if (b != 0) {
            return a / b;
        }
        cout << "Error: Division by zero!" << endl;
        return 0.0;
    }
    
    void printMessage(const string& message) {
        cout << "Message: " << message << endl;
    }
    
    void printSeparator() {
        cout << "------------------------" << endl;
    }
    
    int findMax(int a, int b, int c) {
        return max({a, b, c});
    }
    
    double calculateAverage(double a, double b, double c) {
        return (a + b + c) / 3.0;
    }
    
    bool isPrime(int n) {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        
        for (int i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return false;
            }
        }
        return true;
    }
    
    bool isEven(int n) {
        return n % 2 == 0;
    }
    
    // Pass by value vs reference functions
    void modifyByValue(int x) {
        x = x * 2;
        cout << "Inside modifyByValue: " << x << endl;
    }
    
    void modifyByReference(int& x) {
        x = x * 2;
        cout << "Inside modifyByReference: " << x << endl;
    }
    
    void printArray(int arr[], int size) {
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
    
    void doubleArrayElements(int arr[], int size) {
        for (int i = 0; i < size; i++) {
            arr[i] *= 2;
        }
    }
    
    int calculateSum(const vector<int>& vec) {
        int sum = 0;
        for (int val : vec) {
            sum += val;
        }
        return sum;
    }
    
    int findMaxInVector(const vector<int>& vec) {
        return *max_element(vec.begin(), vec.end());
    }
    
    // Overloaded functions
    int calculateArea(int side) {  // Square
        return side * side;
    }
    
    int calculateArea(int length, int width) {  // Rectangle
        return length * width;
    }
    
    double calculateArea(double radius) {  // Circle
        return 3.14159 * radius * radius;
    }
    
    double calculateArea(double base, double height, bool isTriangle) {  // Triangle
        if (isTriangle) {
            return 0.5 * base * height;
        }
        return base * height;
    }
    
    void printValue(int value) {
        cout << "Integer value: " << value << endl;
    }
    
    void printValue(double value) {
        cout << "Double value: " << value << endl;
    }
    
    void printValue(const string& value) {
        cout << "String value: " << value << endl;
    }
    
    void printValue(char value) {
        cout << "Character value: " << value << endl;
    }
    
    int getMax(int a, int b) {
        return (a > b) ? a : b;
    }
    
    double getMax(double a, double b) {
        return (a > b) ? a : b;
    }
    
    int getMax(int a, int b, int c) {
        return max({a, b, c});
    }
    
    // Recursive functions
    long long factorial(int n) {
        if (n <= 1) {
            return 1;
        }
        return n * factorial(n - 1);
    }
    
    int fibonacci(int n) {
        if (n <= 1) {
            return n;
        }
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
    
    int power(int base, int exp) {
        if (exp == 0) {
            return 1;
        }
        if (exp == 1) {
            return base;
        }
        
        int half = power(base, exp / 2);
        if (exp % 2 == 0) {
            return half * half;
        } else {
            return base * half * half;
        }
    }
    
    int sumOfDigits(int n) {
        if (n == 0) {
            return 0;
        }
        return (n % 10) + sumOfDigits(n / 10);
    }
    
    void printBinary(int n) {
        if (n > 1) {
            printBinary(n / 2);
        }
        cout << (n % 2);
    }
    
    void towerOfHanoi(int n, char from, char to, char aux) {
        if (n == 1) {
            cout << "Move disk 1 from " << from << " to " << to << endl;
            return;
        }
        
        towerOfHanoi(n - 1, from, aux, to);
        cout << "Move disk " << n << " from " << from << " to " << to << endl;
        towerOfHanoi(n - 1, aux, to, from);
    }
    
    // Advanced function concepts
    int powerWithDefault(int base, int exponent = 2) {
        int result = 1;
        for (int i = 0; i < exponent; i++) {
            result *= base;
        }
        return result;
    }
    
    void printInfo(const string& name, int age = 0, const string& profession = "Unknown") {
        cout << "Name: " << name;
        if (age > 0) {
            cout << ", Age: " << age;
        }
        if (profession != "Unknown") {
            cout << ", Profession: " << profession;
        }
        cout << endl;
    }
    
    // Inline functions
    inline int square(int x) {
        return x * x;
    }
    
    inline int cube(int x) {
        return x * x * x;
    }
    
    void calculateSumAndProduct(int a, int b, int& sum, int& product) {
        sum = a + b;
        product = a * b;
    }
    
    // Variable arguments simulation
    double calculateVariableAverage(int count, ...) {
        va_list args;
        va_start(args, count);
        
        double sum = 0.0;
        for (int i = 0; i < count; i++) {
            sum += va_arg(args, double);
        }
        
        va_end(args);
        return sum / count;
    }
};

// Test function with comprehensive examples
void runTests() {
    Functions func;
    
    cout << "=== FUNCTIONS IN C++ ===" << endl;
    cout << "Comprehensive guide to function concepts and applications" << endl;
    
    // Test basic functions
    func.basicFunctions();
    
    // Test pass by value vs reference
    func.passByValueVsReference();
    
    // Test function overloading
    func.functionOverloading();
    
    // Test recursive functions
    func.recursiveFunctions();
    
    // Test advanced concepts
    func.advancedFunctionConcepts();
    
    // Test function pointers and lambdas
    func.functionPointersAndLambdas();
    
    cout << "\n=== INTERACTIVE SECTION ===" << endl;
    cout << "Enter two numbers for basic operations: ";
    int a, b;
    cin >> a >> b;
    
    // Create simple calculator using functions
    auto calculator = [](int x, int y, char op) -> double {
        switch (op) {
            case '+': return x + y;
            case '-': return x - y;
            case '*': return x * y;
            case '/': return (y != 0) ? static_cast<double>(x) / y : 0;
            default: return 0;
        }
    };
    
    cout << "Results:" << endl;
    cout << a << " + " << b << " = " << calculator(a, b, '+') << endl;
    cout << a << " - " << b << " = " << calculator(a, b, '-') << endl;
    cout << a << " * " << b << " = " << calculator(a, b, '*') << endl;
    cout << a << " / " << b << " = " << calculator(a, b, '/') << endl;
    
    cout << "\nEnter a number to calculate its factorial: ";
    int n;
    cin >> n;
    
    function<long long(int)> factorialLambda = [&factorialLambda](int num) -> long long {
        return (num <= 1) ? 1 : num * factorialLambda(num - 1);
    };
    
    if (n >= 0 && n <= 20) {
        cout << n << "! = " << factorialLambda(n) << endl;
    } else {
        cout << "Please enter a number between 0 and 20." << endl;
    }
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. FUNCTION FUNDAMENTALS:
   - Function declaration vs definition
   - Function signature and overloading resolution
   - Return types and parameter passing mechanisms
   - Function scope and lifetime of variables

2. PARAMETER PASSING:
   - Pass by value vs pass by reference vs pass by pointer
   - Const correctness and parameter qualifiers
   - Performance implications of different passing methods
   - When to use each passing mechanism

3. FUNCTION OVERLOADING:
   - Overloading rules and resolution process
   - Ambiguity resolution in overloaded functions
   - Best practices for designing overloaded functions
   - Overloading vs default parameters

4. RECURSION:
   - Base case and recursive case design
   - Stack overflow and recursion depth limits
   - Tail recursion and optimization
   - Iterative vs recursive solutions trade-offs

5. ADVANCED CONCEPTS:
   - Inline functions and when to use them
   - Function pointers and their applications
   - Lambda functions and closures
   - Function templates and generic programming

6. BEST PRACTICES:
   - Single responsibility principle for functions
   - Function naming conventions and documentation
   - Error handling and return value conventions
   - Performance considerations and optimization

KEY TAKEAWAYS:
- Functions promote code reusability and modularity
- Choose appropriate parameter passing based on performance and semantics
- Function overloading provides flexibility while maintaining type safety
- Recursion is powerful but requires careful design to avoid stack overflow
- Modern C++ features like lambdas enhance functional programming capabilities
- Always consider performance implications of function calls in critical code
*/
