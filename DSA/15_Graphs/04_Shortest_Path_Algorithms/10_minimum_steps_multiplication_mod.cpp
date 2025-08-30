/*
PROBLEM: Minimum Steps to Reach End from Start by Performing Multiplication and Mod Operations
DIFFICULTY: Hard
COMPANIES: Google, Amazon, Microsoft, Facebook
LEETCODE: Similar to several Leetcode problems, but not directly available

PROBLEM STATEMENT:
Given an array arr[] of positive integers and two integers start and end, the task is to find the minimum number of steps required to reach end from start by performing either multiplication or modulo operations. In one step, you can:
1. Multiply the current value by any value in the array
2. Take modulo of the current value with any value in the array

Example:
Input: arr[] = {2, 3}, start = 1, end = 6
Output: 2
Explanation: 
Step 1: 1 * 3 = 3
Step 2: 3 * 2 = 6

Input: arr[] = {2, 5, 7}, start = 3, end = 30
Output: 2
Explanation: 
Step 1: 3 * 2 = 6
Step 2: 6 * 5 = 30

APPROACH & INTUITION:
This problem can be approached as a shortest path problem in a graph where:
- Nodes represent possible values we can reach
- Edges represent transformations using either multiplication or modulo operations

The key insights:
1. We can use BFS to find the shortest path (minimum steps)
2. We need to prevent cycles by using a visited set
3. We should set a reasonable upper bound to prevent infinite search space
4. The graph is implicit - we generate edges as we explore

Since the problem involves multiplication, the search space can grow rapidly, so we need to be careful about:
1. Setting a maximum value bound
2. Efficient exploration of the search space
3. Cycle detection

TIME COMPLEXITY: O(V + E) where V is the number of reachable values (bounded by MAX_VALUE) and E is the number of operations
SPACE COMPLEXITY: O(V) for the queue and visited set

SDE II INTERVIEW FOCUS:
- Handling potentially infinite search spaces
- Identifying problems that can be modeled as graph traversals
- Optimizing graph traversal with proper pruning
- Handling edge cases (start == end, unreachable end, etc.)

VARIATIONS:
1. Find all possible paths with minimum steps
2. Allow additional operations (addition, subtraction, etc.)
3. Find minimum steps with a maximum value constraint
*/

#include <bits/stdc++.h>
using namespace std;

class MinimumStepsMultiplicationMod {
public:
    // APPROACH 1: BFS to find the shortest path
    static int minSteps(vector<int>& arr, int start, int end) {
        // If start and end are the same, no steps needed
        if (start == end) {
            return 0;
        }
        
        // Set a reasonable upper bound for values to prevent infinite search
        const int MAX_VALUE = 100000;
        
        // Queue for BFS: (value, steps)
        queue<pair<int, int>> q;
        q.push({start, 0});
        
        // Keep track of visited values to avoid cycles
        unordered_set<int> visited;
        visited.insert(start);
        
        // BFS to find the shortest path
        while (!q.empty()) {
            auto [value, steps] = q.front();
            q.pop();
            
            // Try multiplication with each array element
            for (int num : arr) {
                long long newValue = static_cast<long long>(value) * num;
                
                // Check if the new value is within bounds
                if (newValue > MAX_VALUE) {
                    continue;
                }
                
                // If we've reached the end, return the steps
                if (newValue == end) {
                    return steps + 1;
                }
                
                // If this value hasn't been visited, add it to the queue
                if (visited.find(newValue) == visited.end()) {
                    visited.insert(newValue);
                    q.push({static_cast<int>(newValue), steps + 1});
                }
            }
            
            // Try modulo operation with each array element
            for (int num : arr) {
                // Skip if num is 0 or 1 (mod by 0 is undefined, mod by 1 always gives 0)
                if (num <= 1) {
                    continue;
                }
                
                int newValue = value % num;
                
                // If we've reached the end, return the steps
                if (newValue == end) {
                    return steps + 1;
                }
                
                // If this value hasn't been visited, add it to the queue
                if (visited.find(newValue) == visited.end()) {
                    visited.insert(newValue);
                    q.push({newValue, steps + 1});
                }
            }
        }
        
        // If we can't reach the end, return -1
        return -1;
    }
    
    // APPROACH 2: Bidirectional BFS for potentially faster convergence
    static int minStepsBidirectional(vector<int>& arr, int start, int end) {
        // If start and end are the same, no steps needed
        if (start == end) {
            return 0;
        }
        
        const int MAX_VALUE = 100000;
        
        // Forward queue: (value, steps)
        queue<pair<int, int>> qForward;
        qForward.push({start, 0});
        
        // Backward queue: (value, steps)
        queue<pair<int, int>> qBackward;
        qBackward.push({end, 0});
        
        // Forward visited map: value -> steps
        unordered_map<int, int> visitedForward;
        visitedForward[start] = 0;
        
        // Backward visited map: value -> steps
        unordered_map<int, int> visitedBackward;
        visitedBackward[end] = 0;
        
        // Bidirectional BFS
        while (!qForward.empty() && !qBackward.empty()) {
            // Process one level from forward search
            int size = qForward.size();
            for (int i = 0; i < size; i++) {
                auto [value, steps] = qForward.front();
                qForward.pop();
                
                // Try multiplication with each array element
                for (int num : arr) {
                    long long newValue = static_cast<long long>(value) * num;
                    
                    if (newValue > MAX_VALUE) {
                        continue;
                    }
                    
                    // If we've met the backward search, we've found a path
                    if (visitedBackward.find(newValue) != visitedBackward.end()) {
                        return steps + 1 + visitedBackward[newValue];
                    }
                    
                    // If this value hasn't been visited from forward search
                    if (visitedForward.find(newValue) == visitedForward.end()) {
                        visitedForward[newValue] = steps + 1;
                        qForward.push({static_cast<int>(newValue), steps + 1});
                    }
                }
                
                // Try modulo operation with each array element
                for (int num : arr) {
                    if (num <= 1) {
                        continue;
                    }
                    
                    int newValue = value % num;
                    
                    // If we've met the backward search, we've found a path
                    if (visitedBackward.find(newValue) != visitedBackward.end()) {
                        return steps + 1 + visitedBackward[newValue];
                    }
                    
                    // If this value hasn't been visited from forward search
                    if (visitedForward.find(newValue) == visitedForward.end()) {
                        visitedForward[newValue] = steps + 1;
                        qForward.push({newValue, steps + 1});
                    }
                }
            }
            
            // Process one level from backward search
            size = qBackward.size();
            for (int i = 0; i < size; i++) {
                auto [value, steps] = qBackward.front();
                qBackward.pop();
                
                // For backward search, we need to find values that can lead to 'value'
                
                // For multiplication: prev * num = value ==> prev = value / num
                for (int num : arr) {
                    // Skip if num is 0 (can't divide by 0)
                    if (num == 0) {
                        continue;
                    }
                    
                    // Only consider if value is divisible by num
                    if (value % num == 0) {
                        int prevValue = value / num;
                        
                        // If we've met the forward search, we've found a path
                        if (visitedForward.find(prevValue) != visitedForward.end()) {
                            return steps + 1 + visitedForward[prevValue];
                        }
                        
                        // If this value hasn't been visited from backward search
                        if (visitedBackward.find(prevValue) == visitedBackward.end()) {
                            visitedBackward[prevValue] = steps + 1;
                            qBackward.push({prevValue, steps + 1});
                        }
                    }
                }
                
                // For modulo: prev % num = value
                // This is more complex since multiple values can have the same modulo
                // We need to check all possible values that could have generated 'value'
                for (int num : arr) {
                    // Skip if num is 0 or 1
                    if (num <= 1) {
                        continue;
                    }
                    
                    // Generate possible previous values
                    for (int k = 0; k * num + value < MAX_VALUE && k < num; k++) {
                        int prevValue = k * num + value;
                        
                        // If we've met the forward search, we've found a path
                        if (visitedForward.find(prevValue) != visitedForward.end()) {
                            return steps + 1 + visitedForward[prevValue];
                        }
                        
                        // If this value hasn't been visited from backward search
                        if (visitedBackward.find(prevValue) == visitedBackward.end()) {
                            visitedBackward[prevValue] = steps + 1;
                            qBackward.push({prevValue, steps + 1});
                        }
                    }
                }
            }
        }
        
        // If we can't reach the end, return -1
        return -1;
    }
    
    // VARIATION 1: Find all possible paths with minimum steps
    static vector<vector<int>> findAllMinimumPaths(vector<int>& arr, int start, int end) {
        if (start == end) {
            return {{start}};
        }
        
        const int MAX_VALUE = 100000;
        
        // First find the minimum steps using standard BFS
        int minStepsNeeded = minSteps(arr, start, end);
        
        if (minStepsNeeded == -1) {
            return {}; // No path exists
        }
        
        // Now find all paths with exactly that many steps
        vector<vector<int>> result;
        
        // Queue for BFS: (value, steps, path)
        queue<tuple<int, int, vector<int>>> q;
        q.push({start, 0, {start}});
        
        // BFS to find all minimum paths
        while (!q.empty()) {
            auto [value, steps, path] = q.front();
            q.pop();
            
            // If we've reached the target with the minimum steps
            if (value == end && steps == minStepsNeeded) {
                result.push_back(path);
                continue;
            }
            
            // If we've used more than the minimum steps, don't explore further
            if (steps >= minStepsNeeded) {
                continue;
            }
            
            // Try multiplication with each array element
            for (int num : arr) {
                long long newValue = static_cast<long long>(value) * num;
                
                if (newValue > MAX_VALUE) {
                    continue;
                }
                
                vector<int> newPath = path;
                newPath.push_back(newValue);
                
                q.push({static_cast<int>(newValue), steps + 1, newPath});
            }
            
            // Try modulo operation with each array element
            for (int num : arr) {
                if (num <= 1) {
                    continue;
                }
                
                int newValue = value % num;
                
                vector<int> newPath = path;
                newPath.push_back(newValue);
                
                q.push({newValue, steps + 1, newPath});
            }
        }
        
        return result;
    }
    
    // VARIATION 2: Allow additional operations (addition, subtraction)
    static int minStepsWithMoreOperations(vector<int>& arr, int start, int end) {
        if (start == end) {
            return 0;
        }
        
        const int MAX_VALUE = 100000;
        
        // Queue for BFS: (value, steps)
        queue<pair<int, int>> q;
        q.push({start, 0});
        
        // Keep track of visited values
        unordered_set<int> visited;
        visited.insert(start);
        
        // BFS to find the shortest path
        while (!q.empty()) {
            auto [value, steps] = q.front();
            q.pop();
            
            // Try all operations with each array element
            for (int num : arr) {
                // Multiplication
                long long mul = static_cast<long long>(value) * num;
                if (mul <= MAX_VALUE && visited.find(mul) == visited.end()) {
                    if (mul == end) return steps + 1;
                    visited.insert(mul);
                    q.push({static_cast<int>(mul), steps + 1});
                }
                
                // Modulo (skip if num <= 1)
                if (num > 1) {
                    int mod = value % num;
                    if (visited.find(mod) == visited.end()) {
                        if (mod == end) return steps + 1;
                        visited.insert(mod);
                        q.push({mod, steps + 1});
                    }
                }
                
                // Addition
                long long add = static_cast<long long>(value) + num;
                if (add <= MAX_VALUE && visited.find(add) == visited.end()) {
                    if (add == end) return steps + 1;
                    visited.insert(add);
                    q.push({static_cast<int>(add), steps + 1});
                }
                
                // Subtraction
                long long sub = value - num;
                if (sub >= 0 && visited.find(sub) == visited.end()) {
                    if (sub == end) return steps + 1;
                    visited.insert(sub);
                    q.push({static_cast<int>(sub), steps + 1});
                }
            }
        }
        
        return -1;
    }
    
    // VARIATION 3: Find minimum steps with a maximum value constraint
    static int minStepsWithMaxValueConstraint(vector<int>& arr, int start, int end, int maxValueAllowed) {
        if (start == end) {
            return 0;
        }
        
        if (start > maxValueAllowed || end > maxValueAllowed) {
            return -1; // Impossible to reach
        }
        
        // Queue for BFS: (value, steps)
        queue<pair<int, int>> q;
        q.push({start, 0});
        
        // Keep track of visited values
        unordered_set<int> visited;
        visited.insert(start);
        
        // BFS to find the shortest path
        while (!q.empty()) {
            auto [value, steps] = q.front();
            q.pop();
            
            // Try multiplication with each array element
            for (int num : arr) {
                long long newValue = static_cast<long long>(value) * num;
                
                // Check if the new value is within constraints
                if (newValue > maxValueAllowed) {
                    continue;
                }
                
                // If we've reached the end, return the steps
                if (newValue == end) {
                    return steps + 1;
                }
                
                // If this value hasn't been visited, add it to the queue
                if (visited.find(newValue) == visited.end()) {
                    visited.insert(newValue);
                    q.push({static_cast<int>(newValue), steps + 1});
                }
            }
            
            // Try modulo operation with each array element
            for (int num : arr) {
                if (num <= 1) {
                    continue;
                }
                
                int newValue = value % num;
                
                // If we've reached the end, return the steps
                if (newValue == end) {
                    return steps + 1;
                }
                
                // If this value hasn't been visited, add it to the queue
                if (visited.find(newValue) == visited.end()) {
                    visited.insert(newValue);
                    q.push({newValue, steps + 1});
                }
            }
        }
        
        // If we can't reach the end, return -1
        return -1;
    }
};

// Test cases
int main() {
    cout << "=== MINIMUM STEPS MULTIPLICATION MOD ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<int> arr1 = {2, 3};
    int start1 = 1, end1 = 6;
    
    cout << "Array: ";
    for (int num : arr1) {
        cout << num << " ";
    }
    cout << "\nStart: " << start1 << ", End: " << end1 << endl;
    
    int steps1 = MinimumStepsMultiplicationMod::minSteps(arr1, start1, end1);
    cout << "Minimum steps: " << (steps1 == -1 ? "Not possible" : to_string(steps1)) << endl;
    
    // Test Case 2: More complex example
    cout << "\nTest Case 2: More complex example\n";
    vector<int> arr2 = {2, 5, 7};
    int start2 = 3, end2 = 30;
    
    cout << "Array: ";
    for (int num : arr2) {
        cout << num << " ";
    }
    cout << "\nStart: " << start2 << ", End: " << end2 << endl;
    
    int steps2 = MinimumStepsMultiplicationMod::minSteps(arr2, start2, end2);
    cout << "Minimum steps: " << (steps2 == -1 ? "Not possible" : to_string(steps2)) << endl;
    
    // Test Case 3: Unreachable end
    cout << "\nTest Case 3: Unreachable end\n";
    vector<int> arr3 = {2, 4, 6};
    int start3 = 1, end3 = 3;
    
    cout << "Array: ";
    for (int num : arr3) {
        cout << num << " ";
    }
    cout << "\nStart: " << start3 << ", End: " << end3 << endl;
    
    int steps3 = MinimumStepsMultiplicationMod::minSteps(arr3, start3, end3);
    cout << "Minimum steps: " << (steps3 == -1 ? "Not possible" : to_string(steps3)) << endl;
    
    // Test Case 4: Using modulo operation
    cout << "\nTest Case 4: Using modulo operation\n";
    vector<int> arr4 = {2, 5, 7};
    int start4 = 13, end4 = 1;
    
    cout << "Array: ";
    for (int num : arr4) {
        cout << num << " ";
    }
    cout << "\nStart: " << start4 << ", End: " << end4 << endl;
    
    int steps4 = MinimumStepsMultiplicationMod::minSteps(arr4, start4, end4);
    cout << "Minimum steps: " << (steps4 == -1 ? "Not possible" : to_string(steps4)) << endl;
    
    // Test Case 5: Bidirectional BFS
    cout << "\nTest Case 5: Bidirectional BFS\n";
    vector<int> arr5 = {2, 3, 5};
    int start5 = 1, end5 = 100;
    
    cout << "Array: ";
    for (int num : arr5) {
        cout << num << " ";
    }
    cout << "\nStart: " << start5 << ", End: " << end5 << endl;
    
    int steps5_normal = MinimumStepsMultiplicationMod::minSteps(arr5, start5, end5);
    int steps5_bidirectional = MinimumStepsMultiplicationMod::minStepsBidirectional(arr5, start5, end5);
    
    cout << "Minimum steps (normal BFS): " << (steps5_normal == -1 ? "Not possible" : to_string(steps5_normal)) << endl;
    cout << "Minimum steps (bidirectional BFS): " << (steps5_bidirectional == -1 ? "Not possible" : to_string(steps5_bidirectional)) << endl;
    
    // Test Case 6: Find all minimum paths
    cout << "\nTest Case 6: Find all minimum paths\n";
    vector<int> arr6 = {2, 3};
    int start6 = 1, end6 = 6;
    
    cout << "Array: ";
    for (int num : arr6) {
        cout << num << " ";
    }
    cout << "\nStart: " << start6 << ", End: " << end6 << endl;
    
    vector<vector<int>> paths6 = MinimumStepsMultiplicationMod::findAllMinimumPaths(arr6, start6, end6);
    cout << "All minimum paths (" << paths6.size() << " paths):\n";
    for (const auto& path : paths6) {
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Test Case 7: With additional operations
    cout << "\nTest Case 7: With additional operations (add, subtract)\n";
    vector<int> arr7 = {2, 3};
    int start7 = 1, end7 = 6;
    
    cout << "Array: ";
    for (int num : arr7) {
        cout << num << " ";
    }
    cout << "\nStart: " << start7 << ", End: " << end7 << endl;
    
    int steps7 = MinimumStepsMultiplicationMod::minStepsWithMoreOperations(arr7, start7, end7);
    cout << "Minimum steps with more operations: " << (steps7 == -1 ? "Not possible" : to_string(steps7)) << endl;
    
    // Test Case 8: With maximum value constraint
    cout << "\nTest Case 8: With maximum value constraint\n";
    vector<int> arr8 = {2, 3, 5};
    int start8 = 1, end8 = 15, maxValue8 = 10;
    
    cout << "Array: ";
    for (int num : arr8) {
        cout << num << " ";
    }
    cout << "\nStart: " << start8 << ", End: " << end8 << ", Max Value: " << maxValue8 << endl;
    
    int steps8 = MinimumStepsMultiplicationMod::minStepsWithMaxValueConstraint(arr8, start8, end8, maxValue8);
    cout << "Minimum steps with max value constraint: " << (steps8 == -1 ? "Not possible" : to_string(steps8)) << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Modeling:
   - Recognizing the problem as a shortest path problem
   - Understanding when to use BFS vs DFS for finding the shortest path
   - Dealing with an implicit graph (generated during traversal)

2. Search Space Considerations:
   - Setting appropriate bounds to prevent infinite search
   - Pruning strategies to improve efficiency
   - Trade-offs between different approaches (normal BFS vs bidirectional BFS)

3. Edge Cases:
   - When start equals end (0 steps)
   - When end is unreachable
   - Dealing with large values and potential overflows
   - Empty array or arrays with specific values (e.g., only containing 1)

4. Optimizations:
   - Using bidirectional search for faster convergence
   - Early termination when the target is found
   - Avoiding unnecessary operations (e.g., modulo by 1)
   - Efficient handling of the visited set

5. Real-world Applications:
   - Puzzle-solving algorithms
   - State transformation problems
   - Path planning with constraints
   - Resource allocation optimization

COMMON MISTAKES TO AVOID:
1. Not properly handling the visited set, leading to cycles
2. Forgetting to check for integer overflow in multiplication
3. Not setting a proper upper bound, resulting in excessive search
4. Incorrect handling of edge cases (e.g., modulo by 0)
5. Inefficient search strategy leading to exponential time complexity

RELATED PROBLEMS:
1. Open the Lock (LeetCode 752)
2. Word Ladder (LeetCode 127)
3. Jump Game III (LeetCode 1306)
4. Water Jug Problem
5. 8-Puzzle Problem
*/
