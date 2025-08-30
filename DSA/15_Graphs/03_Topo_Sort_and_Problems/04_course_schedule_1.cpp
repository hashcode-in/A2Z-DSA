/*
PROBLEM: Course Schedule I
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Facebook, Microsoft, Uber
LEETCODE: https://leetcode.com/problems/course-schedule/

PROBLEM STATEMENT:
There are a total of numCourses courses you have to take, labeled from 0 to numCourses-1.
Some courses may have prerequisites, for example to take course 0 you have to first take course 1,
which is expressed as a pair: [0,1].

Given the total number of courses and a list of prerequisite pairs, is it possible for you to finish all courses?

Example 1:
Input: numCourses = 2, prerequisites = [[1,0]]
Output: true
Explanation: There are a total of 2 courses to take. To take course 1 you should have finished course 0.
So it is possible.

Example 2:
Input: numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false
Explanation: There are a total of 2 courses to take. To take course 1 you should have finished course 0,
and to take course 0 you should also have finished course 1. So it is impossible.

APPROACH & INTUITION:
This problem can be solved using topological sort or cycle detection:
1. Represent the courses and their prerequisites as a directed graph where:
   - Each course is a vertex
   - Each prerequisite [a,b] means there's an edge from b to a (to take course a, you need to finish b first)
2. Check if the graph contains a cycle. If it does, return false (impossible to finish all courses)
3. If no cycle is found, return true (possible to finish all courses)

We can use either DFS-based or BFS-based (Kahn's algorithm) approach for cycle detection.

TIME COMPLEXITY: O(V + E) where V is the number of vertices (courses) and E is the number of edges (prerequisites)
SPACE COMPLEXITY: O(V) for the visited and recursion stack arrays

SDE II INTERVIEW FOCUS:
- Understanding the graph representation of the problem
- Efficient cycle detection in directed graphs
- Handling edge cases (no courses, no prerequisites)
- Time and space complexity analysis

VARIATIONS:
1. Return the order in which to take the courses (Course Schedule II)
2. Handle courses with multiple prerequisite options (can take A or B before C)
3. Minimum number of semesters to complete all courses with limited courses per semester
*/

#include <bits/stdc++.h>
using namespace std;

class CourseSchedule {
public:
    // APPROACH 1: DFS-based Cycle Detection
    static bool canFinish_DFS(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list
        vector<vector<int>> adj(numCourses);
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course); // To take course, first take prerequisite
        }
        
        // 0: unvisited, 1: visiting (in current DFS path), 2: visited (completely explored)
        vector<int> visited(numCourses, 0);
        
        // Check for cycles using DFS
        for (int i = 0; i < numCourses; i++) {
            if (visited[i] == 0) {
                if (hasCycle_DFS(adj, i, visited)) {
                    return false; // Cycle detected, impossible to finish
                }
            }
        }
        
        return true; // No cycle found, possible to finish all courses
    }
    
private:
    // Helper function to detect cycle using DFS
    static bool hasCycle_DFS(vector<vector<int>>& adj, int node, vector<int>& visited) {
        // Mark current node as visiting
        visited[node] = 1;
        
        // Visit all neighbors
        for (int neighbor : adj[node]) {
            // If unvisited, recursively check for cycle
            if (visited[neighbor] == 0) {
                if (hasCycle_DFS(adj, neighbor, visited)) {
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
        
        return false; // No cycle found in this DFS path
    }
    
public:
    // APPROACH 2: BFS-based Cycle Detection (Kahn's Algorithm)
    static bool canFinish_BFS(int numCourses, vector<vector<int>>& prerequisites) {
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
        
        int visitedCount = 0;
        
        // Process courses in topological order
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            visitedCount++;
            
            // Process all courses that depend on the current course
            for (int nextCourse : adj[current]) {
                // Reduce in-degree of dependent course
                if (--inDegree[nextCourse] == 0) {
                    q.push(nextCourse);
                }
            }
        }
        
        // If all courses were visited, no cycle exists
        return visitedCount == numCourses;
    }
    
    // VARIATION 1: Find courses that can't be completed due to cycles
    static vector<int> findUncompletableCourses(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list
        vector<vector<int>> adj(numCourses);
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course);
        }
        
        // Use BFS (Kahn's algorithm) to find courses in cycles
        vector<int> inDegree(numCourses, 0);
        for (int i = 0; i < numCourses; i++) {
            for (int neighbor : adj[i]) {
                inDegree[neighbor]++;
            }
        }
        
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<bool> visited(numCourses, false);
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            visited[current] = true;
            
            for (int neighbor : adj[current]) {
                if (--inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // Collect unvisited courses (those in cycles)
        vector<int> uncompletableCourses;
        for (int i = 0; i < numCourses; i++) {
            if (!visited[i]) {
                uncompletableCourses.push_back(i);
            }
        }
        
        return uncompletableCourses;
    }
    
    // VARIATION 2: Minimum number of courses to remove to make schedule possible
    static int minCoursesToRemove(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list
        vector<vector<int>> adj(numCourses);
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course);
        }
        
        // Use BFS (Kahn's algorithm) to count removable courses
        vector<int> inDegree(numCourses, 0);
        for (int i = 0; i < numCourses; i++) {
            for (int neighbor : adj[i]) {
                inDegree[neighbor]++;
            }
        }
        
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        int visitedCount = 0;
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            visitedCount++;
            
            for (int neighbor : adj[current]) {
                if (--inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // Minimum courses to remove = courses in cycles
        return numCourses - visitedCount;
    }
    
    // VARIATION 3: Determine if all courses can be completed within k semesters
    // Assuming you can take any number of courses in a semester as long as prerequisites are met
    static bool canFinishWithinSemesters(int numCourses, vector<vector<int>>& prerequisites, int k) {
        // Build adjacency list
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int prerequisite = prereq[1];
            adj[prerequisite].push_back(course);
            inDegree[course]++;
        }
        
        // Use BFS to calculate the minimum number of semesters required
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        int semesters = 0;
        int coursesCompleted = 0;
        
        while (!q.empty() && semesters < k) {
            int levelSize = q.size();
            semesters++;
            
            // Process all courses for the current semester
            for (int i = 0; i < levelSize; i++) {
                int current = q.front();
                q.pop();
                coursesCompleted++;
                
                for (int neighbor : adj[current]) {
                    if (--inDegree[neighbor] == 0) {
                        q.push(neighbor);
                    }
                }
            }
        }
        
        // Check if all courses were completed within k semesters
        return coursesCompleted == numCourses && semesters <= k;
    }
};

// Utility function to print vector
void printVector(const vector<int>& vec) {
    for (int num : vec) {
        cout << num << " ";
    }
    cout << endl;
}

// Test cases
int main() {
    cout << "=== COURSE SCHEDULE I ===\n\n";
    
    // Test Case 1: Possible to finish
    cout << "Test Case 1: Possible to finish\n";
    int numCourses1 = 2;
    vector<vector<int>> prerequisites1 = {{1, 0}};
    
    cout << "Number of Courses: " << numCourses1 << endl;
    cout << "Prerequisites: [";
    for (const auto& prereq : prerequisites1) {
        cout << "[" << prereq[0] << "," << prereq[1] << "] ";
    }
    cout << "]\n";
    
    bool canFinish1_DFS = CourseSchedule::canFinish_DFS(numCourses1, prerequisites1);
    bool canFinish1_BFS = CourseSchedule::canFinish_BFS(numCourses1, prerequisites1);
    
    cout << "Can Finish (DFS): " << (canFinish1_DFS ? "Yes" : "No") << endl;
    cout << "Can Finish (BFS): " << (canFinish1_BFS ? "Yes" : "No") << endl;
    
    // Test Case 2: Impossible to finish (cycle)
    cout << "\nTest Case 2: Impossible to finish (cycle)\n";
    int numCourses2 = 2;
    vector<vector<int>> prerequisites2 = {{1, 0}, {0, 1}};
    
    cout << "Number of Courses: " << numCourses2 << endl;
    cout << "Prerequisites: [";
    for (const auto& prereq : prerequisites2) {
        cout << "[" << prereq[0] << "," << prereq[1] << "] ";
    }
    cout << "]\n";
    
    bool canFinish2_DFS = CourseSchedule::canFinish_DFS(numCourses2, prerequisites2);
    bool canFinish2_BFS = CourseSchedule::canFinish_BFS(numCourses2, prerequisites2);
    
    cout << "Can Finish (DFS): " << (canFinish2_DFS ? "Yes" : "No") << endl;
    cout << "Can Finish (BFS): " << (canFinish2_BFS ? "Yes" : "No") << endl;
    
    // Find uncompletable courses
    vector<int> uncompletableCourses2 = CourseSchedule::findUncompletableCourses(numCourses2, prerequisites2);
    cout << "Uncompletable Courses: ";
    printVector(uncompletableCourses2);
    
    // Minimum courses to remove
    int minRemove2 = CourseSchedule::minCoursesToRemove(numCourses2, prerequisites2);
    cout << "Minimum Courses to Remove: " << minRemove2 << endl;
    
    // Test Case 3: Complex dependency graph
    cout << "\nTest Case 3: Complex dependency graph\n";
    int numCourses3 = 6;
    vector<vector<int>> prerequisites3 = {
        {1, 0}, {2, 1}, {3, 2}, {4, 3}, {5, 4}, {0, 5} // Cycle: 0->1->2->3->4->5->0
    };
    
    cout << "Number of Courses: " << numCourses3 << endl;
    
    bool canFinish3 = CourseSchedule::canFinish_BFS(numCourses3, prerequisites3);
    cout << "Can Finish: " << (canFinish3 ? "Yes" : "No") << endl;
    
    vector<int> uncompletableCourses3 = CourseSchedule::findUncompletableCourses(numCourses3, prerequisites3);
    cout << "Uncompletable Courses: ";
    printVector(uncompletableCourses3);
    
    // Test Case 4: Multiple components, one with cycle
    cout << "\nTest Case 4: Multiple components, one with cycle\n";
    int numCourses4 = 8;
    vector<vector<int>> prerequisites4 = {
        {1, 0}, {2, 1}, // Linear component
        {4, 3}, {5, 4}, {3, 5}, // Cycle component
        {7, 6}  // Another linear component
    };
    
    cout << "Number of Courses: " << numCourses4 << endl;
    
    bool canFinish4 = CourseSchedule::canFinish_BFS(numCourses4, prerequisites4);
    cout << "Can Finish: " << (canFinish4 ? "Yes" : "No") << endl;
    
    vector<int> uncompletableCourses4 = CourseSchedule::findUncompletableCourses(numCourses4, prerequisites4);
    cout << "Uncompletable Courses: ";
    printVector(uncompletableCourses4);
    
    // Test Case 5: Courses within semesters
    cout << "\nTest Case 5: Courses within semesters\n";
    int numCourses5 = 4;
    vector<vector<int>> prerequisites5 = {
        {1, 0}, {2, 1}, {3, 2} // Linear path: 0->1->2->3
    };
    
    cout << "Number of Courses: " << numCourses5 << endl;
    
    int k1 = 2;
    cout << "Can Finish Within " << k1 << " Semesters: " 
         << (CourseSchedule::canFinishWithinSemesters(numCourses5, prerequisites5, k1) ? "Yes" : "No") << endl;
    
    int k2 = 4;
    cout << "Can Finish Within " << k2 << " Semesters: " 
         << (CourseSchedule::canFinishWithinSemesters(numCourses5, prerequisites5, k2) ? "Yes" : "No") << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Interpretation:
   - The Course Schedule problem is essentially a cycle detection problem in a directed graph
   - A cycle indicates that courses have circular dependencies and can't all be completed
   - The graph is built with edges from prerequisites to courses (opposite of input format)

2. DFS vs. BFS Approach:
   - DFS: Uses recursion and a "visiting" state to detect back edges
   - BFS (Kahn's Algorithm): Uses a queue and in-degree to perform topological sort
   - Both are O(V + E) in time complexity, but BFS may be more intuitive for this problem

3. Edge Cases to Consider:
   - No courses (numCourses = 0)
   - No prerequisites (empty prerequisites array)
   - Self-loops (a course requires itself as a prerequisite)
   - Disconnected components (some courses have no relationship to others)

4. Optimizations:
   - Early termination: Once a cycle is detected, return immediately
   - Reusing computations: If we've already determined a course can't be completed, mark it
   - Memoization: Store results for courses we've already processed

5. Extensions:
   - Finding all courses that can't be completed
   - Determining the order in which to take courses (Course Schedule II)
   - Handling multiple prerequisite options (OR dependencies)
   - Calculating minimum semesters needed

COMMON MISTAKES TO AVOID:
1. Building the graph in the wrong direction (edges should be from prerequisites to courses)
2. Not handling the case where there are no courses or no prerequisites
3. Incorrectly implementing the cycle detection algorithm
4. Not properly tracking visited nodes, especially in DFS
5. Confusing the problem with the Course Schedule II problem (which asks for the ordering)

RELATED PROBLEMS:
1. Course Schedule II (find the order of courses)
2. Alien Dictionary (build a dictionary based on character order)
3. Minimum Height Trees (find nodes that can be roots with min height)
4. Redundant Connection II (find an edge causing a cycle in a directed graph)
5. Critical Connections in a Network (find bridges in an undirected graph)

REAL-WORLD APPLICATIONS:
1. Curriculum Planning: Determining if a set of courses with prerequisites can be completed
2. Build Systems: Checking if a software build can succeed given dependencies
3. Task Scheduling: Determining if a set of tasks with dependencies can be completed
4. Project Management: Analyzing feasibility of project plans with task dependencies
5. Resource Allocation: Planning allocation when resources have dependency constraints
*/
