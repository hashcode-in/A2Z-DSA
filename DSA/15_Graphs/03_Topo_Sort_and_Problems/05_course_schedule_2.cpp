/*
PROBLEM: Course Schedule II
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Facebook, Microsoft, Uber
LEETCODE: https://leetcode.com/problems/course-schedule-ii/

PROBLEM STATEMENT:
There are a total of numCourses courses you have to take, labeled from 0 to numCourses-1.
Some courses may have prerequisites, for example to take course 0 you have to first take course 1,
which is expressed as a pair: [0,1].

Given the total number of courses and a list of prerequisite pairs, return the ordering of courses you
should take to finish all courses. If there are many valid answers, return any of them. 
If it is impossible to finish all courses, return an empty array.

Example 1:
Input: numCourses = 2, prerequisites = [[1,0]]
Output: [0,1]
Explanation: There are a total of 2 courses to take. To take course 1 you should have finished course 0.
So the correct course order is [0,1].

Example 2:
Input: numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
Output: [0,1,2,3] or [0,2,1,3]
Explanation: There are a total of 4 courses to take. To take course 3 you should have finished both courses 1 and 2.
Both [0,1,2,3] and [0,2,1,3] are valid answers.

Example 3:
Input: numCourses = 1, prerequisites = []
Output: [0]

Example 4:
Input: numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: []
Explanation: It is impossible to finish all courses due to the cycle.

APPROACH & INTUITION:
This problem is an extension of Course Schedule I, where we need to:
1. Determine if a valid topological sort exists (no cycles in the graph)
2. If it exists, return the topological ordering of the courses

We can use either of these approaches:
1. DFS-based Topological Sort: Use depth-first search with a stack to collect courses in postorder
2. BFS-based Topological Sort (Kahn's Algorithm): Process courses with no prerequisites first

TIME COMPLEXITY: O(V + E) where V is the number of vertices (courses) and E is the number of edges (prerequisites)
SPACE COMPLEXITY: O(V) for the visited array, result array, and recursion stack/queue

SDE II INTERVIEW FOCUS:
- Efficiently implementing topological sort
- Handling edge cases (no courses, cycle detection)
- Understanding the relationship between prerequisites and course ordering
- Time and space complexity analysis

VARIATIONS:
1. Return all possible valid course orderings
2. Find the lexicographically smallest valid ordering
3. Minimum number of semesters to complete all courses with limited courses per semester
*/

#include <bits/stdc++.h>
using namespace std;

class CourseScheduleII {
public:
    // APPROACH 1: DFS-based Topological Sort
    static vector<int> findOrder_DFS(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list
        vector<vector<int>> adj(numCourses);
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course); // To take course, first take prerequisite
        }
        
        // 0: unvisited, 1: visiting (in current DFS path), 2: visited (completely explored)
        vector<int> visited(numCourses, 0);
        vector<int> courseOrder;
        
        // Check for cycles and build topological order
        for (int i = 0; i < numCourses; i++) {
            if (visited[i] == 0) {
                if (hasCycle_DFS(adj, i, visited, courseOrder)) {
                    return {}; // Cycle detected, impossible to finish
                }
            }
        }
        
        // Reverse to get the correct topological order
        reverse(courseOrder.begin(), courseOrder.end());
        
        return courseOrder;
    }
    
private:
    // Helper function to detect cycle using DFS and build topological order
    static bool hasCycle_DFS(vector<vector<int>>& adj, int node, vector<int>& visited, vector<int>& courseOrder) {
        // Mark current node as visiting
        visited[node] = 1;
        
        // Visit all neighbors
        for (int neighbor : adj[node]) {
            // If unvisited, recursively check for cycle
            if (visited[neighbor] == 0) {
                if (hasCycle_DFS(adj, neighbor, visited, courseOrder)) {
                    return true; // Propagate cycle detection
                }
            } 
            // If neighbor is in the current DFS path, cycle detected
            else if (visited[neighbor] == 1) {
                return true;
            }
            // If neighbor is already fully explored (visited[neighbor] == 2), skip
        }
        
        // Mark current node as fully explored
        visited[node] = 2;
        
        // Add to topological order (in reverse order)
        courseOrder.push_back(node);
        
        return false; // No cycle found in this DFS path
    }
    
public:
    // APPROACH 2: BFS-based Topological Sort (Kahn's Algorithm)
    static vector<int> findOrder_BFS(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list and calculate in-degrees
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course);
            inDegree[course]++;
        }
        
        // Enqueue courses with no prerequisites (in-degree = 0)
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> courseOrder;
        
        // Process courses in topological order
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            courseOrder.push_back(current);
            
            // Process all courses that depend on the current course
            for (int nextCourse : adj[current]) {
                // Reduce in-degree of dependent course
                if (--inDegree[nextCourse] == 0) {
                    q.push(nextCourse);
                }
            }
        }
        
        // If not all courses are in the order, there must be a cycle
        if (courseOrder.size() != numCourses) {
            return {};
        }
        
        return courseOrder;
    }
    
    // VARIATION 1: Get all possible valid course orderings
    static vector<vector<int>> getAllPossibleOrders(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list and calculate in-degrees
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course);
            inDegree[course]++;
        }
        
        // Result to store all possible course orderings
        vector<vector<int>> allOrders;
        vector<int> currentOrder;
        
        // Check if a valid topological sort exists
        vector<int> tempOrder = findOrder_BFS(numCourses, prerequisites);
        if (tempOrder.empty()) {
            return allOrders; // No valid order exists
        }
        
        // Use backtracking to find all valid orderings
        findAllTopologicalOrders(adj, inDegree, numCourses, currentOrder, allOrders);
        
        return allOrders;
    }
    
private:
    // Helper function to find all valid topological orderings
    static void findAllTopologicalOrders(vector<vector<int>>& adj, vector<int> inDegree, 
                                        int numCourses, vector<int>& currentOrder, 
                                        vector<vector<int>>& allOrders) {
        // Check if all courses are included in the current order
        if (currentOrder.size() == numCourses) {
            allOrders.push_back(currentOrder);
            return;
        }
        
        // Try all courses with in-degree 0
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0 && find(currentOrder.begin(), currentOrder.end(), i) == currentOrder.end()) {
                // Add current course to the order
                currentOrder.push_back(i);
                
                // Reduce in-degree of all dependent courses
                vector<int> reducedInDegree = inDegree;
                for (int nextCourse : adj[i]) {
                    reducedInDegree[nextCourse]--;
                }
                
                // Recursively find next courses
                findAllTopologicalOrders(adj, reducedInDegree, numCourses, currentOrder, allOrders);
                
                // Backtrack
                currentOrder.pop_back();
            }
        }
    }
    
public:
    // VARIATION 2: Find lexicographically smallest valid ordering
    static vector<int> findLexicographicalOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list and calculate in-degrees
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course);
            inDegree[course]++;
        }
        
        // Use priority queue (min-heap) instead of regular queue
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                pq.push(i);
            }
        }
        
        vector<int> courseOrder;
        
        // Process courses in topological order
        while (!pq.empty()) {
            int current = pq.top();
            pq.pop();
            courseOrder.push_back(current);
            
            // Process all courses that depend on the current course
            for (int nextCourse : adj[current]) {
                // Reduce in-degree of dependent course
                if (--inDegree[nextCourse] == 0) {
                    pq.push(nextCourse);
                }
            }
        }
        
        // If not all courses are in the order, there must be a cycle
        if (courseOrder.size() != numCourses) {
            return {};
        }
        
        return courseOrder;
    }
    
    // VARIATION 3: Minimum semesters needed to complete all courses
    static pair<int, vector<vector<int>>> minSemestersWithCourses(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list and calculate in-degrees
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course);
            inDegree[course]++;
        }
        
        // Enqueue courses with no prerequisites (in-degree = 0)
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<vector<int>> semesterCourses;
        int semesters = 0;
        
        // Process courses in topological order by semesters
        while (!q.empty()) {
            int levelSize = q.size();
            vector<int> currentSemester;
            
            // Process all courses for the current semester
            for (int i = 0; i < levelSize; i++) {
                int current = q.front();
                q.pop();
                currentSemester.push_back(current);
                
                // Reduce in-degree of all dependent courses
                for (int nextCourse : adj[current]) {
                    if (--inDegree[nextCourse] == 0) {
                        q.push(nextCourse);
                    }
                }
            }
            
            semesterCourses.push_back(currentSemester);
            semesters++;
        }
        
        // Check if all courses were included
        int totalIncluded = 0;
        for (const auto& semester : semesterCourses) {
            totalIncluded += semester.size();
        }
        
        if (totalIncluded != numCourses) {
            return {-1, {}}; // Impossible to complete all courses
        }
        
        return {semesters, semesterCourses};
    }
};

// Utility functions
void printVector(const vector<int>& vec) {
    cout << "[";
    for (int i = 0; i < vec.size(); i++) {
        cout << vec[i];
        if (i < vec.size() - 1) cout << ",";
    }
    cout << "]" << endl;
}

void printAllVectors(const vector<vector<int>>& vecs) {
    cout << "[\n";
    for (const auto& vec : vecs) {
        cout << "  ";
        printVector(vec);
    }
    cout << "]" << endl;
}

// Test cases
int main() {
    cout << "=== COURSE SCHEDULE II ===\n\n";
    
    // Test Case 1: Simple linear dependencies
    cout << "Test Case 1: Simple linear dependencies\n";
    int numCourses1 = 2;
    vector<vector<int>> prerequisites1 = {{1, 0}};
    
    cout << "Number of Courses: " << numCourses1 << endl;
    cout << "Prerequisites: [";
    for (const auto& prereq : prerequisites1) {
        cout << "[" << prereq[0] << "," << prereq[1] << "] ";
    }
    cout << "]\n";
    
    cout << "Course Order (DFS): ";
    printVector(CourseScheduleII::findOrder_DFS(numCourses1, prerequisites1));
    
    cout << "Course Order (BFS): ";
    printVector(CourseScheduleII::findOrder_BFS(numCourses1, prerequisites1));
    
    // Test Case 2: Multiple valid orderings
    cout << "\nTest Case 2: Multiple valid orderings\n";
    int numCourses2 = 4;
    vector<vector<int>> prerequisites2 = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    
    cout << "Number of Courses: " << numCourses2 << endl;
    cout << "Prerequisites: [";
    for (const auto& prereq : prerequisites2) {
        cout << "[" << prereq[0] << "," << prereq[1] << "] ";
    }
    cout << "]\n";
    
    cout << "Course Order (DFS): ";
    printVector(CourseScheduleII::findOrder_DFS(numCourses2, prerequisites2));
    
    cout << "Course Order (BFS): ";
    printVector(CourseScheduleII::findOrder_BFS(numCourses2, prerequisites2));
    
    cout << "All Possible Orders: " << endl;
    printAllVectors(CourseScheduleII::getAllPossibleOrders(numCourses2, prerequisites2));
    
    cout << "Lexicographically Smallest Order: ";
    printVector(CourseScheduleII::findLexicographicalOrder(numCourses2, prerequisites2));
    
    // Test Case 3: No prerequisites
    cout << "\nTest Case 3: No prerequisites\n";
    int numCourses3 = 3;
    vector<vector<int>> prerequisites3 = {};
    
    cout << "Number of Courses: " << numCourses3 << endl;
    
    cout << "Course Order (BFS): ";
    printVector(CourseScheduleII::findOrder_BFS(numCourses3, prerequisites3));
    
    // Test Case 4: Cycle (impossible)
    cout << "\nTest Case 4: Cycle (impossible)\n";
    int numCourses4 = 2;
    vector<vector<int>> prerequisites4 = {{1, 0}, {0, 1}};
    
    cout << "Number of Courses: " << numCourses4 << endl;
    cout << "Prerequisites: [";
    for (const auto& prereq : prerequisites4) {
        cout << "[" << prereq[0] << "," << prereq[1] << "] ";
    }
    cout << "]\n";
    
    cout << "Course Order (BFS): ";
    printVector(CourseScheduleII::findOrder_BFS(numCourses4, prerequisites4));
    
    // Test Case 5: Minimum semesters
    cout << "\nTest Case 5: Minimum semesters\n";
    int numCourses5 = 6;
    vector<vector<int>> prerequisites5 = {
        {1, 0}, {2, 1}, {3, 2}, {4, 3}, {5, 4}
    };
    
    cout << "Number of Courses: " << numCourses5 << endl;
    
    auto [minSemesters, semesterCourses] = CourseScheduleII::minSemestersWithCourses(numCourses5, prerequisites5);
    cout << "Minimum Semesters: " << minSemesters << endl;
    cout << "Courses by Semester: " << endl;
    for (int i = 0; i < semesterCourses.size(); i++) {
        cout << "  Semester " << (i + 1) << ": ";
        printVector(semesterCourses[i]);
    }
    
    // Test Case 6: Complex prerequisites
    cout << "\nTest Case 6: Complex prerequisites\n";
    int numCourses6 = 8;
    vector<vector<int>> prerequisites6 = {
        {1, 0}, {2, 0}, {3, 1}, {4, 1}, {5, 2}, {6, 3}, {6, 4}, {7, 5}, {7, 6}
    };
    
    cout << "Number of Courses: " << numCourses6 << endl;
    
    cout << "Course Order (BFS): ";
    printVector(CourseScheduleII::findOrder_BFS(numCourses6, prerequisites6));
    
    auto [minSemesters6, semesterCourses6] = CourseScheduleII::minSemestersWithCourses(numCourses6, prerequisites6);
    cout << "Minimum Semesters: " << minSemesters6 << endl;
    cout << "Courses by Semester: " << endl;
    for (int i = 0; i < semesterCourses6.size(); i++) {
        cout << "  Semester " << (i + 1) << ": ";
        printVector(semesterCourses6[i]);
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Interpretation:
   - Course Schedule II extends Course Schedule I by requiring a valid course ordering
   - A valid ordering is a topological sort of the course dependency graph
   - Multiple valid orderings may exist if courses can be taken in parallel

2. DFS vs. BFS Approach:
   - DFS: Collects courses in postorder and reverses the result
   - BFS (Kahn's Algorithm): Processes courses with no remaining prerequisites first
   - Both approaches have O(V + E) time complexity
   - BFS is more intuitive for this problem as it naturally gives the correct order

3. Edge Cases:
   - No courses (numCourses = 0)
   - No prerequisites (all courses can be taken in any order)
   - Cycle detection (returning empty array if impossible)
   - Disconnected components (independent course groups)

4. Optimizations:
   - Using adjacency list for efficient graph representation
   - Early termination once a cycle is detected
   - Checking if the resulting order includes all courses

5. Extensions:
   - Finding all possible valid orderings (using backtracking)
   - Finding the lexicographically smallest ordering (using priority queue)
   - Calculating minimum semesters needed (level-order traversal)

COMMON MISTAKES TO AVOID:
1. Incorrect graph construction (edges should be from prerequisites to courses)
2. Not handling cycle detection properly
3. Forgetting to reverse the result in DFS-based approach
4. Not checking if all courses are included in the final ordering
5. Inefficient implementations that exceed time or space constraints

RELATED PROBLEMS:
1. Course Schedule I (determine if all courses can be completed)
2. Alien Dictionary (derive character ordering from word comparisons)
3. Minimum Height Trees (find nodes that can be roots with min height)
4. Sequence Reconstruction (check if a sequence can be uniquely reconstructed)
5. Parallel Courses (minimum time to finish all courses with limited parallelism)

REAL-WORLD APPLICATIONS:
1. Curriculum Planning: Determining the order in which courses should be taken
2. Build Systems: Establishing the compilation order for interdependent modules
3. Task Scheduling: Planning the execution order for dependent tasks
4. Dependency Resolution: Resolving package dependencies in software installation
5. Project Management: Determining the order of project phases with dependencies
*/
