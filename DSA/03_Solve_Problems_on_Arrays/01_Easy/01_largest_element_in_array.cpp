#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Largest Element in an Array
DIFFICULTY: Easy
TOPIC: Arrays

PROBLEM STATEMENT:
Given an array arr[] of size n, find the largest element in the array.

APPROACH & INTUITION:
To find the largest element, we need to compare each element with the current maximum.
Several approaches:
1. Linear scan - traverse array once and keep track of maximum
2. Sorting - sort array and return last element
3. Using STL max_element function
4. Recursive approach

Linear scan is most efficient as it requires only one pass through the array.

ALGORITHM (Linear Scan):
1. Initialize max with first element (or INT_MIN)
2. Traverse array from second element
3. For each element, compare with current max
4. Update max if current element is larger
5. Return max after traversing entire array

TIME COMPLEXITY: O(n)
SPACE COMPLEXITY: O(1)
REASONING: We visit each element exactly once, so O(n) time.
Space is constant as we only use one variable to track maximum.

EDGE CASES:
- Empty array (handle based on problem constraints)
- Array with single element
- Array with all same elements
- Array with negative numbers
- Array with INT_MIN/INT_MAX values

SIMILAR PROBLEMS:
- Second largest element
- Smallest element in array
- Kth largest element
- Maximum and minimum in array
*/

// APPROACH 1: LINEAR SCAN (Most Efficient)
class Solution1 {
public:
    int findLargest(vector<int>& arr) {
        // Handle empty array case
        if (arr.empty()) {
            throw invalid_argument("Array cannot be empty");
        }
        
        // Initialize max with first element
        int maxElement = arr[0];
        
        // Traverse from second element
        for (int i = 1; i < arr.size(); i++) {
            if (arr[i] > maxElement) {
                maxElement = arr[i];  // Update max if current element is larger
            }
        }
        
        return maxElement;
    }
};

// APPROACH 2: USING STL MAX_ELEMENT (Clean and Readable)
class Solution2 {
public:
    int findLargest(vector<int>& arr) {
        // Handle empty array case
        if (arr.empty()) {
            throw invalid_argument("Array cannot be empty");
        }
        
        // Use STL max_element function
        auto maxIt = max_element(arr.begin(), arr.end());
        return *maxIt;
    }
};

// APPROACH 3: SORTING APPROACH (Less Efficient but Simple)
class Solution3 {
public:
    int findLargest(vector<int>& arr) {
        // Handle empty array case
        if (arr.empty()) {
            throw invalid_argument("Array cannot be empty");
        }
        
        // Sort the array
        sort(arr.begin(), arr.end());
        
        // Return last element (largest)
        return arr[arr.size() - 1];
    }
};

// APPROACH 4: RECURSIVE APPROACH (Educational Purpose)
class Solution4 {
public:
    int findLargest(vector<int>& arr) {
        // Handle empty array case
        if (arr.empty()) {
            throw invalid_argument("Array cannot be empty");
        }
        
        return findLargestRecursive(arr, 0, arr.size() - 1);
    }
    
private:
    int findLargestRecursive(vector<int>& arr, int left, int right) {
        // Base case: single element
        if (left == right) {
            return arr[left];
        }
        
        // Base case: two elements
        if (right == left + 1) {
            return max(arr[left], arr[right]);
        }
        
        // Divide and conquer
        int mid = left + (right - left) / 2;
        int leftMax = findLargestRecursive(arr, left, mid);
        int rightMax = findLargestRecursive(arr, mid + 1, right);
        
        return max(leftMax, rightMax);
    }
};

// APPROACH 5: USING REDUCE (C++17 Feature)
class Solution5 {
public:
    int findLargest(vector<int>& arr) {
        // Handle empty array case
        if (arr.empty()) {
            throw invalid_argument("Array cannot be empty");
        }
        
        // Use std::reduce with max operation
        return reduce(arr.begin(), arr.end(), arr[0], 
                     [](int a, int b) { return max(a, b); });
    }
};

// TEST CASES
void runTests() {
    Solution1 sol1;
    Solution2 sol2;
    Solution3 sol3;
    Solution4 sol4;
    Solution5 sol5;
    
    // Test cases with expected outputs
    vector<pair<vector<int>, int>> testCases = {
        {{1, 8, 7, 56, 90}, 90},           // Normal case
        {{5}, 5},                          // Single element
        {{1, 1, 1, 1}, 1},                 // All same elements
        {{-5, -2, -8, -1}, -1},            // All negative numbers
        {{0, 0, 0}, 0},                    // All zeros
        {{INT_MAX, 1, 2}, INT_MAX},        // With INT_MAX
        {{INT_MIN, -1, -2}, -1},           // With INT_MIN
        {{10, 5, 8, 20, 3}, 20}           // Mixed positive numbers
    };
    
    cout << "Testing Largest Element Solutions:\n";
    cout << "==================================\n";
    
    for (int testNum = 0; testNum < testCases.size(); testNum++) {
        vector<int> arr = testCases[testNum].first;
        int expected = testCases[testNum].second;
        
        cout << "Test " << (testNum + 1) << ": ";
        cout << "Array: [";
        for (int i = 0; i < arr.size(); i++) {
            cout << arr[i];
            if (i < arr.size() - 1) cout << ", ";
        }
        cout << "] | Expected: " << expected << endl;
        
        // Test all approaches (create copies since sorting modifies array)
        vector<int> arr1 = arr, arr2 = arr, arr3 = arr, arr4 = arr, arr5 = arr;
        
        int result1 = sol1.findLargest(arr1);
        int result2 = sol2.findLargest(arr2);
        int result3 = sol3.findLargest(arr3);  // This modifies the array
        int result4 = sol4.findLargest(arr4);
        int result5 = sol5.findLargest(arr5);
        
        cout << "Linear: " << result1 << " | ";
        cout << "STL: " << result2 << " | ";
        cout << "Sort: " << result3 << " | ";
        cout << "Recursive: " << result4 << " | ";
        cout << "Reduce: " << result5 << endl;
        
        // Verify all approaches give same result
        bool allCorrect = (result1 == expected && result2 == expected && 
                          result3 == expected && result4 == expected && result5 == expected);
        cout << "Status: " << (allCorrect ? "✓ PASS" : "✗ FAIL") << "\n\n";
    }
    
    // Test empty array case
    cout << "Testing Empty Array:\n";
    vector<int> emptyArr;
    try {
        sol1.findLargest(emptyArr);
        cout << "✗ FAIL - Should throw exception for empty array\n";
    } catch (const invalid_argument& e) {
        cout << "✓ PASS - Correctly handled empty array: " << e.what() << "\n";
    }
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. APPROACH SELECTION:
   - Linear scan is optimal: O(n) time, O(1) space
   - STL functions are clean but may have slight overhead
   - Sorting is overkill: O(n log n) time for simple problem
   - Recursive shows algorithmic thinking but uses O(log n) stack space

2. EDGE CASE HANDLING:
   - Empty array: Should we throw exception or return special value?
   - Single element: Base case that should work correctly
   - All same elements: Should return that common value
   - Negative numbers: Algorithm should work correctly

3. COMPLEXITY ANALYSIS:
   - Time: O(n) for linear approaches, O(n log n) for sorting
   - Space: O(1) for iterative, O(log n) for recursive
   - Linear scan is optimal - can't do better than O(n) time

4. FOLLOW-UP QUESTIONS:
   - "How would you find the second largest element?"
   - "What if we need both maximum and minimum?"
   - "How would you handle duplicate maximum values?"
   - "Can you find largest element in a stream of numbers?"

5. OPTIMIZATION NOTES:
   - Early termination not possible (need to check all elements)
   - Can combine with other operations (like finding index)
   - For multiple queries, consider preprocessing

6. COMMON MISTAKES:
   - Not handling empty arrays
   - Initializing max with 0 instead of first element
   - Off-by-one errors in loop bounds
   - Not considering negative numbers

7. VARIATIONS:
   - Find index of largest element
   - Find all occurrences of maximum value
   - Find largest element in each row of 2D array
   - Find kth largest element

8. REAL-WORLD APPLICATIONS:
   - Finding maximum temperature in weather data
   - Finding highest score in games
   - Database query optimization
   - Image processing (finding brightest pixel)
*/
