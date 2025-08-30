#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Data Types
TakeUForward: C++ Data Types

CONCEPT:
Understanding different data types in C++ is fundamental for programming.
This covers:
1. Primitive data types (int, float, char, bool)
2. Size and range of each data type
3. Type modifiers (signed, unsigned, short, long)
4. Memory allocation and storage
5. Type casting and conversions

KEY CONCEPTS:
- sizeof() operator: Returns size in bytes
- Primitive types: int, float, double, char, bool
- Modifiers: signed, unsigned, short, long, long long
- Type limits: Using <climits> and <cfloat>
- Auto keyword: Automatic type deduction

APPROACHES:
1. Basic data types demonstration
2. Size and range analysis
3. Type modifiers exploration
4. Type casting examples
5. Auto type deduction
*/

// APPROACH 1: Basic Data Types Demonstration
// Time Complexity: O(1) - constant time operations
// Space Complexity: O(1) - fixed memory allocation
// Reasoning: Demonstrating fundamental data types and their properties
void basicDataTypes() {
    cout << "=== BASIC DATA TYPES IN C++ ===\n\n";
    
    // Integer types
    int integer = 42;
    short shortInt = 32767;
    long longInt = 2147483647L;
    long long longLongInt = 9223372036854775807LL;
    
    // Floating point types
    float floatNum = 3.14159f;
    double doubleNum = 3.141592653589793;
    long double longDoubleNum = 3.141592653589793238L;
    
    // Character type
    char character = 'A';
    
    // Boolean type
    bool boolean = true;
    
    // Display values and sizes
    cout << "INTEGER TYPES:\n";
    cout << "int: " << integer << " (size: " << sizeof(int) << " bytes)\n";
    cout << "short: " << shortInt << " (size: " << sizeof(short) << " bytes)\n";
    cout << "long: " << longInt << " (size: " << sizeof(long) << " bytes)\n";
    cout << "long long: " << longLongInt << " (size: " << sizeof(long long) << " bytes)\n\n";
    
    cout << "FLOATING POINT TYPES:\n";
    cout << "float: " << floatNum << " (size: " << sizeof(float) << " bytes)\n";
    cout << "double: " << doubleNum << " (size: " << sizeof(double) << " bytes)\n";
    cout << "long double: " << longDoubleNum << " (size: " << sizeof(long double) << " bytes)\n\n";
    
    cout << "OTHER TYPES:\n";
    cout << "char: '" << character << "' (size: " << sizeof(char) << " byte)\n";
    cout << "bool: " << boolalpha << boolean << " (size: " << sizeof(bool) << " byte)\n\n";
}

// APPROACH 2: Signed vs Unsigned Types
// Time Complexity: O(1)
// Space Complexity: O(1)
// Reasoning: Exploring signed and unsigned variations
void signedUnsignedTypes() {
    cout << "=== SIGNED VS UNSIGNED TYPES ===\n\n";
    
    // Signed types (default)
    signed int signedInt = -42;
    signed char signedChar = -128;
    
    // Unsigned types
    unsigned int unsignedInt = 4294967295U;
    unsigned char unsignedChar = 255;
    unsigned short unsignedShort = 65535;
    unsigned long unsignedLong = 4294967295UL;
    
    cout << "SIGNED TYPES:\n";
    cout << "signed int: " << signedInt << " (range: " << INT_MIN << " to " << INT_MAX << ")\n";
    cout << "signed char: " << (int)signedChar << " (range: " << SCHAR_MIN << " to " << SCHAR_MAX << ")\n\n";
    
    cout << "UNSIGNED TYPES:\n";
    cout << "unsigned int: " << unsignedInt << " (range: 0 to " << UINT_MAX << ")\n";
    cout << "unsigned char: " << (int)unsignedChar << " (range: 0 to " << UCHAR_MAX << ")\n";
    cout << "unsigned short: " << unsignedShort << " (range: 0 to " << USHRT_MAX << ")\n";
    cout << "unsigned long: " << unsignedLong << " (range: 0 to " << ULONG_MAX << ")\n\n";
}

// APPROACH 3: Type Limits and Ranges
// Time Complexity: O(1)
// Space Complexity: O(1)
// Reasoning: Displaying limits of different data types
void typeLimitsAndRanges() {
    cout << "=== DATA TYPE LIMITS AND RANGES ===\n\n";
    
    cout << "INTEGER TYPE LIMITS:\n";
    cout << "char: " << CHAR_MIN << " to " << CHAR_MAX << "\n";
    cout << "short: " << SHRT_MIN << " to " << SHRT_MAX << "\n";
    cout << "int: " << INT_MIN << " to " << INT_MAX << "\n";
    cout << "long: " << LONG_MIN << " to " << LONG_MAX << "\n";
    cout << "long long: " << LLONG_MIN << " to " << LLONG_MAX << "\n\n";
    
    cout << "FLOATING POINT LIMITS:\n";
    cout << "float precision: " << FLT_DIG << " digits\n";
    cout << "float range: " << FLT_MIN << " to " << FLT_MAX << "\n";
    cout << "double precision: " << DBL_DIG << " digits\n";
    cout << "double range: " << DBL_MIN << " to " << DBL_MAX << "\n\n";
    
    cout << "MEMORY SIZES:\n";
    cout << "sizeof(char): " << sizeof(char) << " byte(s)\n";
    cout << "sizeof(short): " << sizeof(short) << " byte(s)\n";
    cout << "sizeof(int): " << sizeof(int) << " byte(s)\n";
    cout << "sizeof(long): " << sizeof(long) << " byte(s)\n";
    cout << "sizeof(long long): " << sizeof(long long) << " byte(s)\n";
    cout << "sizeof(float): " << sizeof(float) << " byte(s)\n";
    cout << "sizeof(double): " << sizeof(double) << " byte(s)\n";
    cout << "sizeof(long double): " << sizeof(long double) << " byte(s)\n";
    cout << "sizeof(bool): " << sizeof(bool) << " byte(s)\n\n";
}

// APPROACH 4: Type Casting and Conversions
// Time Complexity: O(1)
// Space Complexity: O(1)
// Reasoning: Demonstrating different types of casting
void typeCastingExamples() {
    cout << "=== TYPE CASTING AND CONVERSIONS ===\n\n";
    
    // Implicit casting (automatic)
    int intVal = 42;
    double doubleVal = intVal;  // int to double
    cout << "IMPLICIT CASTING:\n";
    cout << "int " << intVal << " -> double " << doubleVal << "\n\n";
    
    // Explicit casting (manual)
    double pi = 3.14159;
    int truncatedPi = (int)pi;  // C-style cast
    int truncatedPi2 = int(pi); // Function-style cast
    int truncatedPi3 = static_cast<int>(pi); // C++ style cast
    
    cout << "EXPLICIT CASTING:\n";
    cout << "double " << pi << " -> int " << truncatedPi << " (C-style)\n";
    cout << "double " << pi << " -> int " << truncatedPi2 << " (function-style)\n";
    cout << "double " << pi << " -> int " << truncatedPi3 << " (static_cast)\n\n";
    
    // Character to ASCII and vice versa
    char ch = 'A';
    int ascii = ch;
    char backToChar = 65;
    
    cout << "CHARACTER CONVERSIONS:\n";
    cout << "char '" << ch << "' -> ASCII " << ascii << "\n";
    cout << "ASCII 65 -> char '" << backToChar << "'\n\n";
    
    // Boolean conversions
    bool boolTrue = true;
    bool boolFalse = false;
    int intFromBool1 = boolTrue;
    int intFromBool2 = boolFalse;
    bool boolFromInt1 = 42;
    bool boolFromInt2 = 0;
    
    cout << "BOOLEAN CONVERSIONS:\n";
    cout << "bool true -> int " << intFromBool1 << "\n";
    cout << "bool false -> int " << intFromBool2 << "\n";
    cout << "int 42 -> bool " << boolalpha << boolFromInt1 << "\n";
    cout << "int 0 -> bool " << boolalpha << boolFromInt2 << "\n\n";
}

// APPROACH 5: Auto Type Deduction
// Time Complexity: O(1)
// Space Complexity: O(1)
// Reasoning: Demonstrating automatic type deduction
void autoTypeDeduction() {
    cout << "=== AUTO TYPE DEDUCTION ===\n\n";
    
    // Auto keyword examples
    auto autoInt = 42;           // deduced as int
    auto autoDouble = 3.14;      // deduced as double
    auto autoChar = 'X';         // deduced as char
    auto autoBool = true;        // deduced as bool
    auto autoString = "Hello";   // deduced as const char*
    
    cout << "AUTO TYPE DEDUCTION:\n";
    cout << "auto autoInt = 42; -> " << typeid(autoInt).name() << " (value: " << autoInt << ")\n";
    cout << "auto autoDouble = 3.14; -> " << typeid(autoDouble).name() << " (value: " << autoDouble << ")\n";
    cout << "auto autoChar = 'X'; -> " << typeid(autoChar).name() << " (value: " << autoChar << ")\n";
    cout << "auto autoBool = true; -> " << typeid(autoBool).name() << " (value: " << boolalpha << autoBool << ")\n\n";
    
    // Auto with expressions
    auto sum = 10 + 20;          // int
    auto division = 10.0 / 3;    // double
    auto comparison = (5 > 3);   // bool
    
    cout << "AUTO WITH EXPRESSIONS:\n";
    cout << "auto sum = 10 + 20; -> " << typeid(sum).name() << " (value: " << sum << ")\n";
    cout << "auto division = 10.0 / 3; -> " << typeid(division).name() << " (value: " << division << ")\n";
    cout << "auto comparison = (5 > 3); -> " << typeid(comparison).name() << " (value: " << boolalpha << comparison << ")\n\n";
}

// APPROACH 6: Advanced Data Types
// Time Complexity: O(1)
// Space Complexity: O(1)
// Reasoning: Exploring advanced and derived types
void advancedDataTypes() {
    cout << "=== ADVANCED DATA TYPES ===\n\n";
    
    // Pointers
    int value = 100;
    int* pointer = &value;
    
    cout << "POINTERS:\n";
    cout << "int value = " << value << "\n";
    cout << "int* pointer = &value; -> " << pointer << " (points to " << *pointer << ")\n";
    cout << "sizeof(int*): " << sizeof(int*) << " bytes\n\n";
    
    // Arrays
    int array[5] = {1, 2, 3, 4, 5};
    cout << "ARRAYS:\n";
    cout << "int array[5] = {1, 2, 3, 4, 5};\n";
    cout << "sizeof(array): " << sizeof(array) << " bytes\n";
    cout << "sizeof(array[0]): " << sizeof(array[0]) << " bytes\n";
    cout << "Array length: " << sizeof(array) / sizeof(array[0]) << "\n\n";
    
    // References
    int original = 50;
    int& reference = original;
    
    cout << "REFERENCES:\n";
    cout << "int original = " << original << "\n";
    cout << "int& reference = original; -> " << reference << "\n";
    cout << "Modifying reference...\n";
    reference = 75;
    cout << "original is now: " << original << "\n\n";
    
    // Enums
    enum Color { RED, GREEN, BLUE };
    Color myColor = RED;
    
    cout << "ENUMERATIONS:\n";
    cout << "enum Color { RED, GREEN, BLUE };\n";
    cout << "Color myColor = RED; -> " << myColor << "\n";
    cout << "sizeof(Color): " << sizeof(Color) << " bytes\n\n";
}

// APPROACH 7: Type Safety and Best Practices
// Time Complexity: O(1)
// Space Complexity: O(1)
// Reasoning: Demonstrating type safety concepts
void typeSafetyExamples() {
    cout << "=== TYPE SAFETY AND BEST PRACTICES ===\n\n";
    
    // Avoid implicit conversions that lose data
    cout << "POTENTIAL DATA LOSS:\n";
    double largeDouble = 1234567890.123456789;
    float smallerFloat = largeDouble;  // Precision loss
    int truncatedInt = largeDouble;    // Data loss
    
    cout << "double: " << fixed << setprecision(9) << largeDouble << "\n";
    cout << "float:  " << smallerFloat << " (precision lost)\n";
    cout << "int:    " << truncatedInt << " (fractional part lost)\n\n";
    
    // Use appropriate types for the task
    cout << "CHOOSING APPROPRIATE TYPES:\n";
    
    // For counting small items
    unsigned char count = 255;
    cout << "unsigned char for small counts (0-255): " << (int)count << "\n";
    
    // For large numbers
    long long bigNumber = 1234567890123456789LL;
    cout << "long long for large numbers: " << bigNumber << "\n";
    
    // For precise calculations
    double preciseCalc = 1.0 / 3.0;
    cout << "double for precise calculations: " << setprecision(15) << preciseCalc << "\n\n";
    
    // Const correctness
    const int CONSTANT_VALUE = 100;
    cout << "CONST CORRECTNESS:\n";
    cout << "const int CONSTANT_VALUE = " << CONSTANT_VALUE << "\n";
    cout << "Cannot be modified after initialization\n\n";
}

// Interactive function to explore data types
void interactiveDataTypeExplorer() {
    cout << "=== INTERACTIVE DATA TYPE EXPLORER ===\n\n";
    
    cout << "Enter different values to see their types and properties:\n\n";
    
    // Integer input
    cout << "Enter an integer: ";
    int userInt;
    cin >> userInt;
    cout << "Type: int, Value: " << userInt << ", Size: " << sizeof(userInt) << " bytes\n\n";
    
    // Float input
    cout << "Enter a decimal number: ";
    double userDouble;
    cin >> userDouble;
    cout << "Type: double, Value: " << userDouble << ", Size: " << sizeof(userDouble) << " bytes\n\n";
    
    // Character input
    cout << "Enter a character: ";
    char userChar;
    cin >> userChar;
    cout << "Type: char, Value: '" << userChar << "', ASCII: " << (int)userChar << ", Size: " << sizeof(userChar) << " byte\n\n";
    
    // Boolean input
    cout << "Enter a boolean (1 for true, 0 for false): ";
    bool userBool;
    cin >> userBool;
    cout << "Type: bool, Value: " << boolalpha << userBool << ", Size: " << sizeof(userBool) << " byte\n\n";
}

// Test function with comprehensive examples
void runTests() {
    cout << "=== C++ DATA TYPES COMPREHENSIVE GUIDE ===\n\n";
    
    basicDataTypes();
    signedUnsignedTypes();
    typeLimitsAndRanges();
    typeCastingExamples();
    autoTypeDeduction();
    advancedDataTypes();
    typeSafetyExamples();
    interactiveDataTypeExplorer();
}

int main() {
    runTests();
    
    cout << "=== SUMMARY OF DATA TYPE CONCEPTS ===\n\n";
    cout << "1. Primitive Types: int, float, double, char, bool\n";
    cout << "2. Type Modifiers: signed, unsigned, short, long\n";
    cout << "3. Memory Sizes: Use sizeof() to determine size\n";
    cout << "4. Type Limits: Use <climits> and <cfloat> headers\n";
    cout << "5. Type Casting: Implicit vs explicit conversions\n";
    cout << "6. Auto Keyword: Automatic type deduction\n";
    cout << "7. Type Safety: Choose appropriate types for data\n";
    cout << "8. Const Correctness: Use const for immutable data\n\n";
    
    cout << "Understanding data types is crucial for efficient programming!\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. FUNDAMENTAL CONCEPTS:
   - What are primitive data types in C++?
   - Difference between signed and unsigned types
   - Memory allocation for different types

2. SIZE AND RANGE:
   - How to determine size of data types?
   - Platform-dependent vs platform-independent sizes
   - Why long long was introduced?

3. TYPE CONVERSIONS:
   - Implicit vs explicit type casting
   - When does data loss occur?
   - Best practices for type conversions

4. PERFORMANCE CONSIDERATIONS:
   - Memory usage of different types
   - Cache efficiency with appropriate types
   - When to use smaller types vs larger types

5. COMMON PITFALLS:
   - Integer overflow and underflow
   - Precision loss in floating point
   - Mixing signed and unsigned types

6. MODERN C++ FEATURES:
   - Auto keyword and type deduction
   - Strong typing vs weak typing
   - Type aliases with using/typedef

7. BEST PRACTICES:
   - Choosing appropriate types for data
   - Const correctness
   - Avoiding implicit conversions

8. REAL-WORLD APPLICATIONS:
   - Memory-constrained environments
   - High-precision calculations
   - System programming considerations

9. ADVANCED TOPICS:
   - Custom data types (structs, classes)
   - Template type deduction
   - Type traits and SFINAE

10. DEBUGGING AND OPTIMIZATION:
    - Using sizeof for memory analysis
    - Type-related compiler warnings
    - Profile-guided type selection
*/
