/*
Problem: Ninja's Training (DP-7)
Platform: TakeUForward DP Series
Difficulty: Medium

PROBLEM STATEMENT:
A ninja is planing for training. He has 'N' days for training. Each day, he can perform any one of these three activities:
- Running (activity 0)
- Fighting (activity 1) 
- Learning new moves (activity 2)

Each activity has some merit points on each day. Merit points for activity j on ith day is given by points[i][j].
If a ninja chooses activity j on ith day, he can't choose the same activity on (i+1)th day.

Find the maximum merit points that the ninja can earn.

EXAMPLES:
Input: points = [[1,2,5], [3,1,1], [3,3,1]]
Output: 11
Explanation: Day 0: activity 2 (5 points), Day 1: activity 0 (3 points), Day 2: activity 1 (3 points) = 5+3+3 = 11

Input: points = [[10,40,70], [20,50,80], [30,60,90]]
Output: 210
Explanation: Day 0: activity 2 (70), Day 1: activity 2 (80), Day 2: activity 2 (90) = 240
Wait, this violates constraint. Correct: Day 0: activity 2 (70), Day 1: activity 1 (50), Day 2: activity 2 (90) = 210

APPROACH & INTUITION:
This is a classic DP problem where we need to make optimal choices with constraints.

Key Insights:
1. On each day, we have 3 choices but can't repeat the previous day's activity
2. We want to maximize total points over all days
3. Current day's decision depends on previous day's choice - overlapping subproblems
4. Optimal substructure: optimal solution contains optimal solutions to subproblems

State Definition: dp[i][j] = maximum points from day i to last day, if we choose activity j on day i
Recurrence: dp[i][j] = points[i][j] + max(dp[i+1][k]) where k != j

Alternative State: dp[i][last] = maximum points from day 0 to i, where last is the activity chosen on day i-1
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // APPROACH 1: Recursive Solution (Top-Down)
    // Time: O(3^n), Space: O(n) - recursion stack
    int solveRecursive(int day, int last, vector<vector<int>>& points) {
        // Base case: if we've processed all days
        if (day == points.size()) {
            return 0;
        }
        
        int maxPoints = 0;
        // Try all 3 activities for current day
        for (int activity = 0; activity < 3; activity++) {
            // Can't choose same activity as previous day
            if (activity != last) {
                int currentPoints = points[day][activity] + 
                                  solveRecursive(day + 1, activity, points);
                maxPoints = max(maxPoints, currentPoints);
            }
        }
        
        return maxPoints;
    }
    
    // APPROACH 2: Memoization (Top-Down DP)
    // Time: O(n * 4), Space: O(n * 4) + O(n) recursion stack
    int solveMemoization(int day, int last, vector<vector<int>>& points, 
                        vector<vector<int>>& memo) {
        // Base case
        if (day == points.size()) {
            return 0;
        }
        
        // Check if already computed
        if (memo[day][last] != -1) {
            return memo[day][last];
        }
        
        int maxPoints = 0;
        for (int activity = 0; activity < 3; activity++) {
            if (activity != last) {
                int currentPoints = points[day][activity] + 
                                  solveMemoization(day + 1, activity, points, memo);
                maxPoints = max(maxPoints, currentPoints);
            }
        }
        
        return memo[day][last] = maxPoints;
    }
    
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time: O(n * 4), Space: O(n * 4)
    int solveTabulation(vector<vector<int>>& points) {
        int n = points.size();
        // dp[i][j] = max points from day 0 to i, where j is last activity chosen
        // j = 3 means no activity chosen yet (for day 0)
        vector<vector<int>> dp(n, vector<int>(4, 0));
        
        // Base case: Day 0
        dp[0][0] = max(points[0][1], points[0][2]); // If last was 0, choose from 1,2
        dp[0][1] = max(points[0][0], points[0][2]); // If last was 1, choose from 0,2
        dp[0][2] = max(points[0][0], points[0][1]); // If last was 2, choose from 0,1
        dp[0][3] = max({points[0][0], points[0][1], points[0][2]}); // No previous activity
        
        // Fill the DP table
        for (int day = 1; day < n; day++) {
            for (int last = 0; last < 4; last++) {
                dp[day][last] = 0;
                for (int activity = 0; activity < 3; activity++) {
                    if (activity != last) {
                        int currentPoints = points[day][activity] + dp[day-1][activity];
                        dp[day][last] = max(dp[day][last], currentPoints);
                    }
                }
            }
        }
        
        return dp[n-1][3]; // Maximum points with no constraint on last day
    }
    
    // APPROACH 4: Space Optimized Tabulation
    // Time: O(n * 4), Space: O(4) = O(1)
    int solveSpaceOptimized(vector<vector<int>>& points) {
        int n = points.size();
        // Only need previous day's values
        vector<int> prev(4, 0);
        
        // Base case: Day 0
        prev[0] = max(points[0][1], points[0][2]);
        prev[1] = max(points[0][0], points[0][2]);
        prev[2] = max(points[0][0], points[0][1]);
        prev[3] = max({points[0][0], points[0][1], points[0][2]});
        
        for (int day = 1; day < n; day++) {
            vector<int> curr(4, 0);
            for (int last = 0; last < 4; last++) {
                for (int activity = 0; activity < 3; activity++) {
                    if (activity != last) {
                        int currentPoints = points[day][activity] + prev[activity];
                        curr[last] = max(curr[last], currentPoints);
                    }
                }
            }
            prev = curr;
        }
        
        return prev[3];
    }
    
    // APPROACH 5: Alternative DP State Definition
    // dp[i][j] = max points from day i to end, choosing activity j on day i
    int solveAlternativeDP(vector<vector<int>>& points) {
        int n = points.size();
        vector<vector<int>> dp(n + 1, vector<int>(3, 0));
        
        // Fill from last day backwards
        for (int day = n - 1; day >= 0; day--) {
            for (int activity = 0; activity < 3; activity++) {
                int maxNext = 0;
                // Find max from next day (excluding same activity)
                for (int nextActivity = 0; nextActivity < 3; nextActivity++) {
                    if (nextActivity != activity) {
                        maxNext = max(maxNext, dp[day + 1][nextActivity]);
                    }
                }
                dp[day][activity] = points[day][activity] + maxNext;
            }
        }
        
        // Return maximum from day 0
        return max({dp[0][0], dp[0][1], dp[0][2]});
    }
    
    // Main function to solve the problem
    int ninjaTraining(int n, vector<vector<int>>& points) {
        return solveSpaceOptimized(points);
    }
};

// Test function
void testNinjaTraining() {
    Solution sol;
    
    // Test Case 1
    vector<vector<int>> points1 = {{1,2,5}, {3,1,1}, {3,3,1}};
    cout << "Test 1 - Expected: 11, Got: " << sol.ninjaTraining(3, points1) << endl;
    
    // Test Case 2
    vector<vector<int>> points2 = {{10,40,70}, {20,50,80}, {30,60,90}};
    cout << "Test 2 - Expected: 210, Got: " << sol.ninjaTraining(3, points2) << endl;
    
    // Test Case 3: Single day
    vector<vector<int>> points3 = {{1,2,3}};
    cout << "Test 3 - Expected: 3, Got: " << sol.ninjaTraining(1, points3) << endl;
    
    // Test Case 4: Two days
    vector<vector<int>> points4 = {{1,2,3}, {3,2,1}};
    cout << "Test 4 - Expected: 5, Got: " << sol.ninjaTraining(2, points4) << endl;
    
    // Performance comparison
    vector<vector<int>> largePoints(1000, vector<int>(3));
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 3; j++) {
            largePoints[i][j] = rand() % 100 + 1;
        }
    }
    
    auto start = chrono::high_resolution_clock::now();
    int result = sol.ninjaTraining(1000, largePoints);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Large test (1000 days): " << result << " (Time: " << duration.count() << " microseconds)" << endl;
}

int main() {
    testNinjaTraining();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Solution:
   - Time: O(3^n) - each day we have 3 choices, leading to exponential growth
   - Space: O(n) - recursion stack depth
   - Issues: Exponential time, many repeated subproblems

2. Memoization:
   - Time: O(n * 4) - n days, 4 possible last activities (0,1,2,3)
   - Space: O(n * 4) + O(n) - DP table + recursion stack
   - Optimization: Eliminates repeated subproblems

3. Tabulation:
   - Time: O(n * 4) - same as memoization
   - Space: O(n * 4) - DP table only, no recursion stack
   - Benefits: Iterative approach, better space locality

4. Space Optimized:
   - Time: O(n * 4) - same time complexity
   - Space: O(4) = O(1) - only store previous day's values
   - Best approach: Optimal time and space

5. Alternative DP:
   - Time: O(n * 3 * 3) = O(n) - for each day and activity, check 3 next activities
   - Space: O(n * 3) - different state representation
   - Different perspective: forward vs backward thinking

KEY INSIGHTS FOR INTERVIEWS:

1. State Design: Choose state representation carefully
   - dp[i][last] vs dp[i][activity] - both valid but different meanings
   
2. Constraint Handling: "Can't repeat previous activity"
   - Encode constraint in state (last activity parameter)
   
3. Base Cases: Handle boundary conditions
   - Day 0: no previous activity constraint
   - Last day: no future days to consider
   
4. Space Optimization: 
   - Only need previous day's information
   - Reduce O(n) space to O(1)
   
5. Multiple Approaches: Show different thinking patterns
   - Top-down (memoization) vs Bottom-up (tabulation)
   - Forward DP vs Backward DP

COMMON MISTAKES:
1. Wrong state definition
2. Incorrect base case handling
3. Not handling the constraint properly
4. Off-by-one errors in indexing
5. Not considering all possible activities

This problem teaches fundamental DP concepts:
- State design with constraints
- Optimization with multiple choices
- Space optimization techniques
- Different DP formulations for same problem
*/
