#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Time Complexity Analysis in C++
TakeUForward: https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/

CONCEPT:
Time complexity is a computational complexity that describes the amount of computer time it takes
to run an algorithm. It's expressed using Big O notation and helps us analyze and compare the
efficiency of different algorithms. Understanding time complexity is crucial for writing efficient code.

TIME COMPLEXITY CATEGORIES:
1. O(1) - Constant time: Operations that take the same time regardless of input size
2. O(log n) - Logarithmic time: Operations that divide the problem in half each step
3. O(n) - Linear time: Operations that scale linearly with input size
4. O(n log n) - Linearithmic time: Common in efficient sorting algorithms
5. O(n²) - Quadratic time: Nested loops over the input
6. O(2^n) - Exponential time: Recursive algorithms with multiple branches
7. O(n!) - Factorial time: Algorithms that generate all permutations

APPROACHES:
1. Constant time operations: Array access, arithmetic operations
2. Linear time operations: Single loop traversals, linear search
3. Quadratic time operations: Nested loops, bubble sort
4. Logarithmic time operations: Binary search, tree operations
*/

class TimeComplexityAnalysis {
public:
    // APPROACH 1: O(1) - Constant Time Operations
    // Time Complexity: O(1) - Always takes the same time regardless of input size
    // Space Complexity: O(1) - Uses constant extra space
    // Reasoning: Direct access operations, arithmetic calculations
    void constantTimeOperations() {
        cout << "\n=== O(1) - Constant Time Operations ===" << endl;
        
        // Array element access - O(1)
        vector<int> arr = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
        cout << "Array size: " << arr.size() << endl;
        
        auto start = chrono::high_resolution_clock::now();
        
        // These operations are O(1) regardless of array size
        cout << "First element: " << arr[0] << endl;
        cout << "Last element: " << arr[arr.size()-1] << endl;
        cout << "Middle element: " << arr[arr.size()/2] << endl;
        
        // Arithmetic operations - O(1)
        int a = 1000000, b = 2000000;
        int sum = a + b;
        int product = a * b;
        cout << "Sum: " << sum << ", Product: " << product << endl;
        
        // Hash table operations (average case) - O(1)
        unordered_map<string, int> hashMap;
        hashMap["key1"] = 100;
        hashMap["key2"] = 200;
        cout << "Hash map lookup: " << hashMap["key1"] << endl;
        
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "Time taken: " << duration.count() << " microseconds" << endl;
        
        cout << "Key insight: These operations take the same time regardless of data size!" << endl;
    }
    
    // APPROACH 2: O(n) - Linear Time Operations
    // Time Complexity: O(n) - Time increases linearly with input size
    // Space Complexity: O(1) - Uses constant extra space
    // Reasoning: Single loop through all elements
    void linearTimeOperations() {
        cout << "\n=== O(n) - Linear Time Operations ===" << endl;
        
        vector<int> smallArray = {1, 2, 3, 4, 5};
        vector<int> largeArray(10000);
        iota(largeArray.begin(), largeArray.end(), 1); // Fill with 1, 2, 3, ...
        
        cout << "Comparing linear operations on different sized arrays:" << endl;
        
        // Linear search - O(n)
        auto measureLinearSearch = [](const vector<int>& arr, int target) {
            auto start = chrono::high_resolution_clock::now();
            
            int position = -1;
            for (int i = 0; i < arr.size(); i++) {
                if (arr[i] == target) {
                    position = i;
                    break;
                }
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Array size: " << arr.size() 
                 << ", Target: " << target 
                 << ", Found at: " << position 
                 << ", Time: " << duration.count() << " μs" << endl;
        };
        
        measureLinearSearch(smallArray, 5);
        measureLinearSearch(largeArray, 9999); // Worst case - element at end
        
        // Sum calculation - O(n)
        auto measureSum = [](const vector<int>& arr) {
            auto start = chrono::high_resolution_clock::now();
            
            long long sum = 0;
            for (int val : arr) {
                sum += val;
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Sum of array (size " << arr.size() << "): " << sum 
                 << ", Time: " << duration.count() << " μs" << endl;
        };
        
        measureSum(smallArray);
        measureSum(largeArray);
        
        // Finding maximum - O(n)
        auto measureMax = [](const vector<int>& arr) {
            auto start = chrono::high_resolution_clock::now();
            
            int maxVal = arr[0];
            for (int val : arr) {
                if (val > maxVal) {
                    maxVal = val;
                }
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Max in array (size " << arr.size() << "): " << maxVal 
                 << ", Time: " << duration.count() << " μs" << endl;
        };
        
        measureMax(smallArray);
        measureMax(largeArray);
        
        cout << "Key insight: Time increases proportionally with input size!" << endl;
    }
    
    // APPROACH 3: O(n²) - Quadratic Time Operations
    // Time Complexity: O(n²) - Time increases quadratically with input size
    // Space Complexity: O(1) - Uses constant extra space
    // Reasoning: Nested loops, each element compared with every other element
    void quadraticTimeOperations() {
        cout << "\n=== O(n²) - Quadratic Time Operations ===" << endl;
        
        vector<int> smallArray = {5, 2, 8, 1, 9};
        vector<int> mediumArray(100);
        iota(mediumArray.rbegin(), mediumArray.rend(), 1); // Reverse sorted for worst case
        
        cout << "Comparing quadratic operations on different sized arrays:" << endl;
        
        // Bubble Sort - O(n²)
        auto measureBubbleSort = [](vector<int> arr) {
            auto start = chrono::high_resolution_clock::now();
            
            int n = arr.size();
            int comparisons = 0, swaps = 0;
            
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    comparisons++;
                    if (arr[j] > arr[j + 1]) {
                        swap(arr[j], arr[j + 1]);
                        swaps++;
                    }
                }
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Bubble sort (size " << n << "): " 
                 << comparisons << " comparisons, " 
                 << swaps << " swaps, " 
                 << duration.count() << " μs" << endl;
        };
        
        measureBubbleSort(smallArray);
        measureBubbleSort(mediumArray);
        
        // Finding all pairs - O(n²)
        auto measureAllPairs = [](const vector<int>& arr) {
            auto start = chrono::high_resolution_clock::now();
            
            int pairCount = 0;
            for (int i = 0; i < arr.size(); i++) {
                for (int j = i + 1; j < arr.size(); j++) {
                    pairCount++;
                    // Process pair (arr[i], arr[j])
                }
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "All pairs (size " << arr.size() << "): " 
                 << pairCount << " pairs processed, " 
                 << duration.count() << " μs" << endl;
        };
        
        measureAllPairs(smallArray);
        measureAllPairs(mediumArray);
        
        // Selection Sort - O(n²)
        auto measureSelectionSort = [](vector<int> arr) {
            auto start = chrono::high_resolution_clock::now();
            
            int n = arr.size();
            int comparisons = 0;
            
            for (int i = 0; i < n - 1; i++) {
                int minIdx = i;
                for (int j = i + 1; j < n; j++) {
                    comparisons++;
                    if (arr[j] < arr[minIdx]) {
                        minIdx = j;
                    }
                }
                if (minIdx != i) {
                    swap(arr[i], arr[minIdx]);
                }
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Selection sort (size " << n << "): " 
                 << comparisons << " comparisons, " 
                 << duration.count() << " μs" << endl;
        };
        
        measureSelectionSort(smallArray);
        measureSelectionSort(mediumArray);
        
        cout << "Key insight: Time increases quadratically (n² growth)!" << endl;
    }
    
    // APPROACH 4: O(log n) - Logarithmic Time Operations
    // Time Complexity: O(log n) - Time increases logarithmically with input size
    // Space Complexity: O(1) - Uses constant extra space
    // Reasoning: Problem size is halved in each step
    void logarithmicTimeOperations() {
        cout << "\n=== O(log n) - Logarithmic Time Operations ===" << endl;
        
        vector<int> smallSorted = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
        vector<int> largeSorted(100000);
        iota(largeSorted.begin(), largeSorted.end(), 1);
        
        cout << "Comparing logarithmic operations on different sized arrays:" << endl;
        
        // Binary Search - O(log n)
        auto measureBinarySearch = [](const vector<int>& arr, int target) {
            auto start = chrono::high_resolution_clock::now();
            
            int left = 0, right = arr.size() - 1;
            int steps = 0;
            int position = -1;
            
            while (left <= right) {
                steps++;
                int mid = left + (right - left) / 2;
                
                if (arr[mid] == target) {
                    position = mid;
                    break;
                } else if (arr[mid] < target) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Binary search (size " << arr.size() << "): " 
                 << "Target " << target << ", Found at " << position 
                 << ", Steps: " << steps 
                 << ", Time: " << duration.count() << " μs" << endl;
        };
        
        measureBinarySearch(smallSorted, 15);
        measureBinarySearch(largeSorted, 75000);
        
        // Power calculation using exponentiation by squaring - O(log n)
        auto measurePower = [](int base, int exp) {
            auto start = chrono::high_resolution_clock::now();
            
            long long result = 1;
            long long b = base;
            int steps = 0;
            
            while (exp > 0) {
                steps++;
                if (exp % 2 == 1) {
                    result *= b;
                }
                b *= b;
                exp /= 2;
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Power calculation " << base << "^" << exp << ": " 
                 << "Result: " << result 
                 << ", Steps: " << steps 
                 << ", Time: " << duration.count() << " μs" << endl;
        };
        
        measurePower(2, 10);
        measurePower(2, 1000);
        
        // GCD using Euclidean algorithm - O(log min(a,b))
        auto measureGCD = [](int a, int b) {
            auto start = chrono::high_resolution_clock::now();
            
            int steps = 0;
            int originalA = a, originalB = b;
            
            while (b != 0) {
                steps++;
                int temp = b;
                b = a % b;
                a = temp;
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "GCD(" << originalA << ", " << originalB << "): " 
                 << "Result: " << a 
                 << ", Steps: " << steps 
                 << ", Time: " << duration.count() << " μs" << endl;
        };
        
        measureGCD(48, 18);
        measureGCD(1000000, 500000);
        
        cout << "Key insight: Time grows very slowly even for large inputs!" << endl;
    }
    
    // APPROACH 5: O(n log n) - Linearithmic Time Operations
    // Time Complexity: O(n log n) - Common in efficient sorting algorithms
    // Space Complexity: O(log n) to O(n) depending on implementation
    // Reasoning: Divide and conquer algorithms
    void linearithmicTimeOperations() {
        cout << "\n=== O(n log n) - Linearithmic Time Operations ===" << endl;
        
        vector<int> smallArray = {64, 34, 25, 12, 22, 11, 90};
        vector<int> largeArray(10000);
        
        // Generate random data for realistic testing
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 100000);
        
        for (int& val : largeArray) {
            val = dis(gen);
        }
        
        cout << "Comparing O(n log n) operations on different sized arrays:" << endl;
        
        // Merge Sort - O(n log n)
        function<void(vector<int>&, int, int)> mergeSort = [&](vector<int>& arr, int left, int right) {
            if (left < right) {
                int mid = left + (right - left) / 2;
                mergeSort(arr, left, mid);
                mergeSort(arr, mid + 1, right);
                
                // Merge the sorted halves
                vector<int> temp(right - left + 1);
                int i = left, j = mid + 1, k = 0;
                
                while (i <= mid && j <= right) {
                    if (arr[i] <= arr[j]) {
                        temp[k++] = arr[i++];
                    } else {
                        temp[k++] = arr[j++];
                    }
                }
                
                while (i <= mid) temp[k++] = arr[i++];
                while (j <= right) temp[k++] = arr[j++];
                
                for (int i = 0; i < k; i++) {
                    arr[left + i] = temp[i];
                }
            }
        };
        
        auto measureMergeSort = [&](vector<int> arr) {
            auto start = chrono::high_resolution_clock::now();
            
            mergeSort(arr, 0, arr.size() - 1);
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Merge sort (size " << arr.size() << "): " 
                 << duration.count() << " μs" << endl;
        };
        
        measureMergeSort(smallArray);
        measureMergeSort(largeArray);
        
        // Quick Sort (average case) - O(n log n)
        function<void(vector<int>&, int, int)> quickSort = [&](vector<int>& arr, int low, int high) {
            if (low < high) {
                // Partition
                int pivot = arr[high];
                int i = low - 1;
                
                for (int j = low; j < high; j++) {
                    if (arr[j] < pivot) {
                        i++;
                        swap(arr[i], arr[j]);
                    }
                }
                swap(arr[i + 1], arr[high]);
                int pi = i + 1;
                
                quickSort(arr, low, pi - 1);
                quickSort(arr, pi + 1, high);
            }
        };
        
        auto measureQuickSort = [&](vector<int> arr) {
            auto start = chrono::high_resolution_clock::now();
            
            quickSort(arr, 0, arr.size() - 1);
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Quick sort (size " << arr.size() << "): " 
                 << duration.count() << " μs" << endl;
        };
        
        measureQuickSort(smallArray);
        measureQuickSort(largeArray);
        
        // STL sort (typically introsort - O(n log n))
        auto measureSTLSort = [](vector<int> arr) {
            auto start = chrono::high_resolution_clock::now();
            
            sort(arr.begin(), arr.end());
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "STL sort (size " << arr.size() << "): " 
                 << duration.count() << " μs" << endl;
        };
        
        measureSTLSort(smallArray);
        measureSTLSort(largeArray);
        
        cout << "Key insight: Much faster than O(n²) but slower than O(n)!" << endl;
    }
    
    // APPROACH 6: Exponential and Factorial Time Operations
    // Time Complexity: O(2^n) and O(n!) - Very slow for large inputs
    // Space Complexity: O(n) for recursion stack
    // Reasoning: Recursive algorithms with multiple branches
    void exponentialAndFactorialOperations() {
        cout << "\n=== O(2^n) and O(n!) - Exponential/Factorial Time Operations ===" << endl;
        
        cout << "WARNING: These operations become extremely slow for large inputs!" << endl;
        
        // Fibonacci (naive recursive) - O(2^n)
        function<long long(int)> fibonacciNaive = [&](int n) -> long long {
            if (n <= 1) return n;
            return fibonacciNaive(n - 1) + fibonacciNaive(n - 2);
        };
        
        auto measureFibonacci = [&](int n) {
            auto start = chrono::high_resolution_clock::now();
            
            long long result = fibonacciNaive(n);
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Fibonacci(" << n << ") = " << result 
                 << ", Time: " << duration.count() << " μs" << endl;
        };
        
        cout << "Naive Fibonacci (O(2^n)):" << endl;
        for (int i = 10; i <= 35; i += 5) {
            measureFibonacci(i);
        }
        
        // Tower of Hanoi - O(2^n)
        function<int(int)> towerOfHanoiMoves = [&](int n) -> int {
            if (n == 1) return 1;
            return 2 * towerOfHanoiMoves(n - 1) + 1;
        };
        
        cout << "\nTower of Hanoi moves (O(2^n)):" << endl;
        for (int disks = 1; disks <= 20; disks += 3) {
            auto start = chrono::high_resolution_clock::now();
            int moves = towerOfHanoiMoves(disks);
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "Disks: " << disks << ", Moves: " << moves 
                 << ", Time: " << duration.count() << " μs" << endl;
        }
        
        // Permutation generation - O(n!)
        function<int(vector<int>&, int)> generatePermutations = [&](vector<int>& arr, int start) -> int {
            if (start == arr.size()) {
                return 1; // Count this permutation
            }
            
            int count = 0;
            for (int i = start; i < arr.size(); i++) {
                swap(arr[start], arr[i]);
                count += generatePermutations(arr, start + 1);
                swap(arr[start], arr[i]); // backtrack
            }
            return count;
        };
        
        cout << "\nPermutation generation (O(n!)):" << endl;
        for (int n = 1; n <= 8; n++) {
            vector<int> arr(n);
            iota(arr.begin(), arr.end(), 1);
            
            auto start = chrono::high_resolution_clock::now();
            int permCount = generatePermutations(arr, 0);
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "n = " << n << ", Permutations: " << permCount 
                 << ", Time: " << duration.count() << " μs" << endl;
        }
        
        cout << "Key insight: These complexities become impractical very quickly!" << endl;
    }
    
    // APPROACH 7: Space Complexity Analysis
    // Different space complexity examples
    void spaceComplexityAnalysis() {
        cout << "\n=== Space Complexity Analysis ===" << endl;
        
        // O(1) Space - Constant space
        cout << "O(1) Space - Constant space algorithms:" << endl;
        auto constantSpace = [](vector<int>& arr) {
            // Bubble sort in-place
            int n = arr.size();
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (arr[j] > arr[j + 1]) {
                        swap(arr[j], arr[j + 1]);
                    }
                }
            }
        };
        
        vector<int> testArray = {64, 34, 25, 12, 22, 11, 90};
        cout << "Sorting array in-place (uses only a few variables)" << endl;
        constantSpace(testArray);
        
        // O(n) Space - Linear space
        cout << "\nO(n) Space - Linear space algorithms:" << endl;
        auto linearSpace = [](const vector<int>& arr) {
            vector<int> copy = arr; // O(n) space
            sort(copy.begin(), copy.end());
            return copy;
        };
        
        cout << "Creating a copy of array for sorting" << endl;
        vector<int> sorted = linearSpace({5, 2, 8, 1, 9});
        
        // O(log n) Space - Logarithmic space (recursion stack)
        cout << "\nO(log n) Space - Logarithmic space (recursion):" << endl;
        function<int(int, int)> binarySearchRecursive = [&](int target, int depth) -> int {
            cout << "Recursion depth: " << depth << endl;
            if (depth > 3) return -1; // Simulate search
            return binarySearchRecursive(target, depth + 1);
        };
        
        cout << "Binary search recursion stack depth:" << endl;
        binarySearchRecursive(5, 0);
        
        // O(n²) Space - Quadratic space
        cout << "\nO(n²) Space - Quadratic space:" << endl;
        auto quadraticSpace = [](int n) {
            vector<vector<int>> matrix(n, vector<int>(n, 0));
            cout << "Created " << n << "x" << n << " matrix (" << n*n << " elements)" << endl;
            return matrix;
        };
        
        quadraticSpace(5);
        quadraticSpace(10);
        
        cout << "Key insight: Space complexity is as important as time complexity!" << endl;
    }
    
    // APPROACH 8: Best, Average, and Worst Case Analysis
    void bestAverageWorstCaseAnalysis() {
        cout << "\n=== Best, Average, and Worst Case Analysis ===" << endl;
        
        // Quick Sort analysis
        cout << "Quick Sort complexity analysis:" << endl;
        
        // Best case: Already sorted or well-partitioned
        vector<int> bestCase = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        
        // Average case: Random data
        vector<int> averageCase = {5, 2, 8, 1, 9, 3, 7, 4, 6, 10};
        
        // Worst case: Reverse sorted (with naive pivot selection)
        vector<int> worstCase = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
        
        function<void(vector<int>&, int, int, int&)> quickSortWithCount = 
        [&](vector<int>& arr, int low, int high, int& comparisons) {
            if (low < high) {
                int pivot = arr[high];
                int i = low - 1;
                
                for (int j = low; j < high; j++) {
                    comparisons++;
                    if (arr[j] < pivot) {
                        i++;
                        swap(arr[i], arr[j]);
                    }
                }
                swap(arr[i + 1], arr[high]);
                int pi = i + 1;
                
                quickSortWithCount(arr, low, pi - 1, comparisons);
                quickSortWithCount(arr, pi + 1, high, comparisons);
            }
        };
        
        auto analyzeQuickSort = [&](vector<int> arr, const string& caseType) {
            int comparisons = 0;
            auto start = chrono::high_resolution_clock::now();
            
            quickSortWithCount(arr, 0, arr.size() - 1, comparisons);
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << caseType << " case: " << comparisons << " comparisons, " 
                 << duration.count() << " μs" << endl;
        };
        
        analyzeQuickSort(bestCase, "Best");
        analyzeQuickSort(averageCase, "Average");
        analyzeQuickSort(worstCase, "Worst");
        
        // Linear Search analysis
        cout << "\nLinear Search complexity analysis:" << endl;
        vector<int> searchArray = {10, 25, 30, 45, 50, 65, 70, 85, 90, 100};
        
        auto analyzeLinearSearch = [&](int target, const string& caseType) {
            int comparisons = 0;
            auto start = chrono::high_resolution_clock::now();
            
            int position = -1;
            for (int i = 0; i < searchArray.size(); i++) {
                comparisons++;
                if (searchArray[i] == target) {
                    position = i;
                    break;
                }
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << caseType << " case (target=" << target << "): " 
                 << comparisons << " comparisons, found at " << position 
                 << ", " << duration.count() << " μs" << endl;
        };
        
        analyzeLinearSearch(10, "Best");     // First element
        analyzeLinearSearch(50, "Average");  // Middle element
        analyzeLinearSearch(100, "Worst");   // Last element
        analyzeLinearSearch(999, "Worst");   // Not found
        
        cout << "Key insight: Always consider best, average, and worst cases!" << endl;
    }
};

// Test function with comprehensive examples
void runTests() {
    TimeComplexityAnalysis tca;
    
    cout << "=== TIME COMPLEXITY ANALYSIS IN C++ ===" << endl;
    cout << "Understanding algorithm efficiency and Big O notation" << endl;
    
    // Test different time complexities
    tca.constantTimeOperations();
    tca.linearTimeOperations();
    tca.quadraticTimeOperations();
    tca.logarithmicTimeOperations();
    tca.linearithmicTimeOperations();
    tca.exponentialAndFactorialOperations();
    
    // Test space complexity
    tca.spaceComplexityAnalysis();
    
    // Test case analysis
    tca.bestAverageWorstCaseAnalysis();
    
    cout << "\n=== COMPLEXITY COMPARISON SUMMARY ===" << endl;
    cout << "O(1)      - Constant     : Best possible, independent of input size" << endl;
    cout << "O(log n)  - Logarithmic  : Very efficient, grows very slowly" << endl;
    cout << "O(n)      - Linear       : Reasonable, proportional to input" << endl;
    cout << "O(n log n)- Linearithmic : Good for sorting, divide & conquer" << endl;
    cout << "O(n²)     - Quadratic    : Acceptable for small inputs only" << endl;
    cout << "O(2^n)    - Exponential  : Impractical for large inputs" << endl;
    cout << "O(n!)     - Factorial    : Only for very small inputs" << endl;
    
    cout << "\n=== INTERACTIVE SECTION ===" << endl;
    cout << "Enter array size to compare sorting algorithms: ";
    int size;
    cin >> size;
    
    if (size > 0 && size <= 10000) {
        vector<int> testData(size);
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 1000);
        
        for (int& val : testData) {
            val = dis(gen);
        }
        
        cout << "Comparing sorting algorithms on array of size " << size << ":" << endl;
        
        // Bubble Sort
        vector<int> bubbleData = testData;
        auto start = chrono::high_resolution_clock::now();
        
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (bubbleData[j] > bubbleData[j + 1]) {
                    swap(bubbleData[j], bubbleData[j + 1]);
                }
            }
        }
        
        auto end = chrono::high_resolution_clock::now();
        auto bubbleTime = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "Bubble Sort (O(n²)): " << bubbleTime.count() << " μs" << endl;
        
        // STL Sort
        vector<int> stlData = testData;
        start = chrono::high_resolution_clock::now();
        sort(stlData.begin(), stlData.end());
        end = chrono::high_resolution_clock::now();
        auto stlTime = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "STL Sort (O(n log n)): " << stlTime.count() << " μs" << endl;
        
        if (bubbleTime.count() > 0) {
            double speedup = static_cast<double>(bubbleTime.count()) / stlTime.count();
            cout << "STL Sort is " << speedup << "x faster than Bubble Sort!" << endl;
        }
    } else {
        cout << "Please enter a size between 1 and 10000." << endl;
    }
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. BIG O NOTATION FUNDAMENTALS:
   - Understanding worst-case, average-case, and best-case scenarios
   - How to analyze time complexity of algorithms
   - Space complexity vs time complexity trade-offs
   - Asymptotic analysis and growth rates

2. COMMON TIME COMPLEXITIES:
   - O(1): Hash table operations, array access
   - O(log n): Binary search, balanced tree operations
   - O(n): Linear search, single loop traversals
   - O(n log n): Efficient sorting algorithms, divide and conquer
   - O(n²): Nested loops, naive sorting algorithms
   - O(2^n): Recursive algorithms with overlapping subproblems

3. ALGORITHM OPTIMIZATION:
   - Identifying bottlenecks in code
   - Trade-offs between time and space complexity
   - When to use different data structures for optimization
   - Memoization and dynamic programming for optimization

4. PRACTICAL CONSIDERATIONS:
   - Real-world performance vs theoretical complexity
   - Cache effects and memory hierarchy
   - Constant factors and their importance
   - Choosing algorithms based on input characteristics

5. COMPLEXITY ANALYSIS TECHNIQUES:
   - Counting operations and dominant terms
   - Recurrence relations for recursive algorithms
   - Amortized analysis for data structures
   - Probabilistic analysis for randomized algorithms

6. INTERVIEW PROBLEM SOLVING:
   - How to approach complexity analysis in interviews
   - Explaining your reasoning clearly
   - Optimizing solutions step by step
   - Recognizing common complexity patterns

KEY TAKEAWAYS:
- Time complexity helps predict algorithm performance as input grows
- Always consider both time and space complexity in algorithm design
- O(n log n) is often the best achievable for comparison-based sorting
- Exponential complexities become impractical very quickly
- Understanding complexity helps in choosing the right algorithm
- Real-world performance may differ from theoretical analysis due to constants and cache effects
*/
