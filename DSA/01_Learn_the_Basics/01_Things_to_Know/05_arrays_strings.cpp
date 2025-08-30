#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Arrays and Strings in C++
TakeUForward: https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/

CONCEPT:
Arrays and strings are fundamental data structures in programming. Arrays store multiple elements
of the same type in contiguous memory locations, while strings are sequences of characters.
Understanding these structures is crucial for efficient data manipulation and algorithm implementation.

ARRAY TYPES:
1. Static Arrays: Fixed size, stack allocated
2. Dynamic Arrays: Variable size, heap allocated (vectors in C++)
3. Multi-dimensional Arrays: Arrays of arrays

STRING TYPES:
1. C-style strings: Character arrays with null terminator
2. C++ strings: std::string class with rich functionality
3. String literals: Compile-time constant strings

APPROACHES:
1. Static arrays: Fixed size operations - O(1) access, O(n) traversal
2. Dynamic arrays (vectors): Flexible size - O(1) amortized insertion
3. String operations: Various complexities based on operation
4. Multi-dimensional arrays: Matrix operations - O(m*n) for m×n matrix
*/

class ArraysAndStrings {
public:
    // APPROACH 1: Static Arrays
    // Time Complexity: O(1) for access, O(n) for traversal
    // Space Complexity: O(n) where n is array size
    // Reasoning: Contiguous memory allocation provides constant time access
    void staticArrayOperations() {
        cout << "\n=== Static Arrays Example ===" << endl;
        
        // Declaration and initialization
        int arr1[5] = {1, 2, 3, 4, 5};  // Initialize with values
        int arr2[5] = {0};              // Initialize all to 0
        int arr3[5];                    // Uninitialized (garbage values)
        
        cout << "Array 1: ";
        for (int i = 0; i < 5; i++) {
            cout << arr1[i] << " ";
        }
        cout << endl;
        
        // Array traversal and modification
        cout << "Modifying array elements..." << endl;
        for (int i = 0; i < 5; i++) {
            arr1[i] *= 2;  // Double each element
        }
        
        cout << "Modified Array 1: ";
        for (int i = 0; i < 5; i++) {
            cout << arr1[i] << " ";
        }
        cout << endl;
        
        // Array size and memory
        cout << "Array size: " << sizeof(arr1) << " bytes" << endl;
        cout << "Element size: " << sizeof(arr1[0]) << " bytes" << endl;
        cout << "Number of elements: " << sizeof(arr1)/sizeof(arr1[0]) << endl;
    }
    
    // APPROACH 2: Dynamic Arrays (Vectors)
    // Time Complexity: O(1) amortized for push_back, O(1) for access
    // Space Complexity: O(n) where n is number of elements
    // Reasoning: Dynamic resizing with amortized constant time insertion
    void dynamicArrayOperations() {
        cout << "\n=== Dynamic Arrays (Vectors) Example ===" << endl;
        
        // Vector declaration and initialization
        vector<int> vec1;                    // Empty vector
        vector<int> vec2(5, 10);            // 5 elements, all initialized to 10
        vector<int> vec3 = {1, 2, 3, 4, 5}; // Initialize with values
        
        cout << "Vector 2: ";
        for (int x : vec2) {
            cout << x << " ";
        }
        cout << endl;
        
        // Vector operations
        cout << "Vector operations:" << endl;
        vec1.push_back(100);
        vec1.push_back(200);
        vec1.push_back(300);
        
        cout << "Vec1 after push_back: ";
        for (int x : vec1) {
            cout << x << " ";
        }
        cout << endl;
        
        // Vector properties
        cout << "Vec1 size: " << vec1.size() << endl;
        cout << "Vec1 capacity: " << vec1.capacity() << endl;
        cout << "Vec1 empty: " << (vec1.empty() ? "Yes" : "No") << endl;
        
        // Vector access methods
        cout << "First element: " << vec1.front() << endl;
        cout << "Last element: " << vec1.back() << endl;
        cout << "Element at index 1: " << vec1[1] << endl;
        cout << "Element at index 1 (safe): " << vec1.at(1) << endl;
        
        // Vector modification
        vec1.pop_back();
        cout << "After pop_back: ";
        for (int x : vec1) {
            cout << x << " ";
        }
        cout << endl;
    }
    
    // APPROACH 3: Multi-dimensional Arrays
    // Time Complexity: O(1) for access, O(m*n) for traversal
    // Space Complexity: O(m*n) for m×n matrix
    // Reasoning: 2D array stored as contiguous memory with row-major order
    void multiDimensionalArrays() {
        cout << "\n=== Multi-dimensional Arrays Example ===" << endl;
        
        // 2D array declaration and initialization
        int matrix[3][4] = {
            {1, 2, 3, 4},
            {5, 6, 7, 8},
            {9, 10, 11, 12}
        };
        
        cout << "2D Array (Matrix):" << endl;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 4; j++) {
                cout << matrix[i][j] << "\t";
            }
            cout << endl;
        }
        
        // Vector of vectors (dynamic 2D array)
        vector<vector<int>> vec2D = {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 9}
        };
        
        cout << "\n2D Vector:" << endl;
        for (const auto& row : vec2D) {
            for (int val : row) {
                cout << val << "\t";
            }
            cout << endl;
        }
        
        // Matrix operations
        cout << "\nMatrix transpose:" << endl;
        vector<vector<int>> transpose(3, vector<int>(3));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                transpose[j][i] = vec2D[i][j];
            }
        }
        
        for (const auto& row : transpose) {
            for (int val : row) {
                cout << val << "\t";
            }
            cout << endl;
        }
    }
    
    // APPROACH 4: C-style Strings
    // Time Complexity: O(n) for most operations (strlen, strcpy, etc.)
    // Space Complexity: O(n) where n is string length + 1 (null terminator)
    // Reasoning: Character array with null terminator, requires linear traversal
    void cStyleStrings() {
        cout << "\n=== C-style Strings Example ===" << endl;
        
        // C-string declaration and initialization
        char str1[] = "Hello";           // Automatic size calculation
        char str2[20] = "World";         // Fixed size with extra space
        char str3[10];                   // Uninitialized
        
        cout << "String 1: " << str1 << endl;
        cout << "String 2: " << str2 << endl;
        
        // String operations using C library functions
        cout << "Length of str1: " << strlen(str1) << endl;
        
        // String copy
        strcpy(str3, str1);
        cout << "String 3 after copy: " << str3 << endl;
        
        // String concatenation
        strcat(str2, "!");
        cout << "String 2 after concatenation: " << str2 << endl;
        
        // String comparison
        int cmp = strcmp(str1, str3);
        cout << "Comparison result (str1 vs str3): " << cmp << endl;
        
        // Character access and modification
        cout << "Characters in str1: ";
        for (int i = 0; str1[i] != '\0'; i++) {
            cout << str1[i] << " ";
        }
        cout << endl;
        
        // Manual string operations
        cout << "Manual string length calculation: ";
        int len = 0;
        while (str1[len] != '\0') {
            len++;
        }
        cout << len << endl;
    }
    
    // APPROACH 5: C++ Strings (std::string)
    // Time Complexity: Various (O(1) for access, O(n) for search, etc.)
    // Space Complexity: O(n) where n is string length
    // Reasoning: Dynamic string class with optimized operations
    void cppStrings() {
        cout << "\n=== C++ Strings (std::string) Example ===" << endl;
        
        // String declaration and initialization
        string str1 = "Hello";
        string str2("World");
        string str3(5, 'A');        // "AAAAA"
        string str4;                // Empty string
        
        cout << "String 1: " << str1 << endl;
        cout << "String 2: " << str2 << endl;
        cout << "String 3: " << str3 << endl;
        
        // String operations
        cout << "\nString operations:" << endl;
        cout << "Length: " << str1.length() << " or " << str1.size() << endl;
        cout << "Empty: " << (str4.empty() ? "Yes" : "No") << endl;
        
        // String concatenation
        string combined = str1 + " " + str2;
        cout << "Combined: " << combined << endl;
        
        // String access and modification
        cout << "First character: " << str1[0] << endl;
        cout << "Last character: " << str1.back() << endl;
        
        str1[0] = 'h';  // Modify character
        cout << "After modification: " << str1 << endl;
        
        // String search and manipulation
        size_t pos = combined.find("World");
        cout << "Position of 'World': " << pos << endl;
        
        string substr = combined.substr(0, 5);
        cout << "Substring (0, 5): " << substr << endl;
        
        // String comparison
        if (str1 == "hello") {
            cout << "Strings are equal" << endl;
        }
        
        // String iteration
        cout << "Characters: ";
        for (char c : str1) {
            cout << c << " ";
        }
        cout << endl;
    }
    
    // PRACTICAL EXAMPLE: Array algorithms
    // Time Complexity: Various based on algorithm
    // Space Complexity: O(1) to O(n) based on algorithm
    // Reasoning: Common array operations used in competitive programming
    void arrayAlgorithms() {
        cout << "\n=== Array Algorithms Example ===" << endl;
        
        vector<int> arr = {64, 34, 25, 12, 22, 11, 90};
        cout << "Original array: ";
        for (int x : arr) {
            cout << x << " ";
        }
        cout << endl;
        
        // Find maximum and minimum
        int maxVal = *max_element(arr.begin(), arr.end());
        int minVal = *min_element(arr.begin(), arr.end());
        cout << "Maximum: " << maxVal << ", Minimum: " << minVal << endl;
        
        // Linear search
        int target = 25;
        auto it = find(arr.begin(), arr.end(), target);
        if (it != arr.end()) {
            cout << "Found " << target << " at index: " << (it - arr.begin()) << endl;
        }
        
        // Sort array
        sort(arr.begin(), arr.end());
        cout << "Sorted array: ";
        for (int x : arr) {
            cout << x << " ";
        }
        cout << endl;
        
        // Binary search (on sorted array)
        bool found = binary_search(arr.begin(), arr.end(), target);
        cout << "Binary search for " << target << ": " << (found ? "Found" : "Not found") << endl;
        
        // Reverse array
        reverse(arr.begin(), arr.end());
        cout << "Reversed array: ";
        for (int x : arr) {
            cout << x << " ";
        }
        cout << endl;
    }
    
    // PRACTICAL EXAMPLE: String algorithms
    // Time Complexity: Various based on algorithm
    // Space Complexity: O(1) to O(n) based on algorithm
    // Reasoning: Common string operations used in competitive programming
    void stringAlgorithms() {
        cout << "\n=== String Algorithms Example ===" << endl;
        
        string text = "Hello World Programming";
        cout << "Original string: " << text << endl;
        
        // String transformation
        string upperText = text;
        transform(upperText.begin(), upperText.end(), upperText.begin(), ::toupper);
        cout << "Uppercase: " << upperText << endl;
        
        string lowerText = text;
        transform(lowerText.begin(), lowerText.end(), lowerText.begin(), ::tolower);
        cout << "Lowercase: " << lowerText << endl;
        
        // String reversal
        string reversed = text;
        reverse(reversed.begin(), reversed.end());
        cout << "Reversed: " << reversed << endl;
        
        // Palindrome check
        string palindrome = "racecar";
        string revPalindrome = palindrome;
        reverse(revPalindrome.begin(), revPalindrome.end());
        cout << palindrome << " is " << (palindrome == revPalindrome ? "" : "not ") << "a palindrome" << endl;
        
        // Character frequency
        cout << "Character frequency in '" << text << "':" << endl;
        map<char, int> freq;
        for (char c : text) {
            if (c != ' ') {  // Ignore spaces
                freq[tolower(c)]++;
            }
        }
        
        for (const auto& pair : freq) {
            cout << pair.first << ": " << pair.second << " ";
        }
        cout << endl;
        
        // String tokenization
        cout << "Words in the string:" << endl;
        stringstream ss(text);
        string word;
        int wordCount = 0;
        while (ss >> word) {
            cout << ++wordCount << ". " << word << endl;
        }
    }
    
    // ADVANCED EXAMPLE: Memory layout and performance
    // Time Complexity: O(n) for traversal
    // Space Complexity: O(1) additional space
    // Reasoning: Understanding memory layout for optimization
    void memoryAndPerformance() {
        cout << "\n=== Memory Layout and Performance Example ===" << endl;
        
        const int SIZE = 1000;
        int arr[SIZE];
        
        // Initialize array
        for (int i = 0; i < SIZE; i++) {
            arr[i] = i;
        }
        
        cout << "Array memory information:" << endl;
        cout << "Array start address: " << &arr[0] << endl;
        cout << "Array end address: " << &arr[SIZE-1] << endl;
        cout << "Element size: " << sizeof(arr[0]) << " bytes" << endl;
        cout << "Total array size: " << sizeof(arr) << " bytes" << endl;
        
        // Demonstrate cache-friendly access
        cout << "\nCache-friendly vs cache-unfriendly access patterns:" << endl;
        
        // Row-major access (cache-friendly)
        auto start = chrono::high_resolution_clock::now();
        long sum1 = 0;
        for (int i = 0; i < SIZE; i++) {
            sum1 += arr[i];
        }
        auto end = chrono::high_resolution_clock::now();
        auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Sequential access sum: " << sum1 << " (Time: " << duration1.count() << " microseconds)" << endl;
        
        // Vector vs array performance comparison
        vector<int> vec(SIZE);
        for (int i = 0; i < SIZE; i++) {
            vec[i] = i;
        }
        
        start = chrono::high_resolution_clock::now();
        long sum2 = 0;
        for (int i = 0; i < SIZE; i++) {
            sum2 += vec[i];
        }
        end = chrono::high_resolution_clock::now();
        auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Vector access sum: " << sum2 << " (Time: " << duration2.count() << " microseconds)" << endl;
    }
};

// Test function with comprehensive examples
void runTests() {
    ArraysAndStrings as;
    
    cout << "=== ARRAYS AND STRINGS IN C++ ===" << endl;
    cout << "Comprehensive guide to arrays and strings" << endl;
    
    // Test static arrays
    as.staticArrayOperations();
    
    // Test dynamic arrays (vectors)
    as.dynamicArrayOperations();
    
    // Test multi-dimensional arrays
    as.multiDimensionalArrays();
    
    // Test C-style strings
    as.cStyleStrings();
    
    // Test C++ strings
    as.cppStrings();
    
    // Test array algorithms
    as.arrayAlgorithms();
    
    // Test string algorithms
    as.stringAlgorithms();
    
    // Test memory and performance
    as.memoryAndPerformance();
    
    cout << "\n=== INTERACTIVE SECTION ===" << endl;
    cout << "Enter a string to analyze: ";
    string userInput;
    getline(cin, userInput);
    
    cout << "Analysis of '" << userInput << "':" << endl;
    cout << "Length: " << userInput.length() << endl;
    cout << "First character: " << (userInput.empty() ? "N/A" : string(1, userInput[0])) << endl;
    cout << "Last character: " << (userInput.empty() ? "N/A" : string(1, userInput.back())) << endl;
    
    // Count vowels
    int vowelCount = 0;
    for (char c : userInput) {
        char lower = tolower(c);
        if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u') {
            vowelCount++;
        }
    }
    cout << "Vowel count: " << vowelCount << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. ARRAY FUNDAMENTALS:
   - Difference between static and dynamic arrays
   - Memory layout and cache performance implications
   - Array vs vector trade-offs in C++
   - Multi-dimensional array storage (row-major vs column-major)

2. STRING FUNDAMENTALS:
   - C-style strings vs C++ strings comparison
   - String immutability and memory management
   - String encoding (ASCII, UTF-8, Unicode)
   - Performance considerations for string operations

3. MEMORY MANAGEMENT:
   - Stack vs heap allocation for arrays
   - Memory fragmentation and allocation strategies
   - Cache locality and performance optimization
   - Memory leaks and proper cleanup

4. COMMON OPERATIONS:
   - Time complexity of various array/string operations
   - In-place vs out-of-place algorithms
   - Searching and sorting algorithms
   - String pattern matching algorithms

5. BEST PRACTICES:
   - When to use arrays vs vectors vs other containers
   - Bounds checking and memory safety
   - Const correctness for read-only operations
   - Exception safety in string operations

6. ADVANCED CONCEPTS:
   - Move semantics for strings and vectors
   - Small string optimization (SSO)
   - Memory pools and custom allocators
   - SIMD operations for array processing

KEY TAKEAWAYS:
- Arrays provide O(1) access but fixed size limitations
- Vectors offer dynamic sizing with minimal performance overhead
- String operations vary in complexity - understand the costs
- Memory layout affects performance significantly
- Choose the right data structure based on use case requirements
- Always consider bounds checking and memory safety
*/
