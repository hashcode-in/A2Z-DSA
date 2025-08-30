/*
PROBLEM: Alien Dictionary
DIFFICULTY: Hard
COMPANIES: Google, Facebook, Amazon, Microsoft, Airbnb
LEETCODE: https://leetcode.com/problems/alien-dictionary/

PROBLEM STATEMENT:
There is a new alien language that uses the English alphabet. However, the order of letters
is unknown to you. You are given a list of strings words from the alien language's dictionary,
where the strings are sorted lexicographically by the rules of this language.

Derive the order of letters in this language, and return a string of the unique letters
sorted in lexicographically increasing order by the alien language's rules. If there is no
solution, return "". If there are multiple solutions, return any of them.

Example 1:
Input: words = ["wrt", "wrf", "er", "ett", "rftt"]
Output: "wertf"
Explanation:
From "wrt" and "wrf", we know 't' comes before 'f'.
From "wrt" and "er", we know 'w' comes before 'e'.
From "er" and "ett", we know 'r' comes before 't'.
From "ett" and "rftt", we know 'e' comes before 'r'.
So the order is: "wertf"

Example 2:
Input: words = ["z", "x"]
Output: "zx"
Explanation: From "z" and "x", we know 'z' comes before 'x'.

Example 3:
Input: words = ["z", "x", "z"]
Output: ""
Explanation: The order is invalid, as "z" appears before and after "x".

APPROACH & INTUITION:
This problem can be solved using topological sort:
1. Build a directed graph where:
   - Each character in the alphabet is a vertex
   - If character 'a' comes before 'b' in the alien ordering, add an edge from 'a' to 'b'
2. Build the graph by comparing adjacent words in the given list
3. Perform topological sort on the graph to get the ordering
4. If a cycle is detected, return "" (invalid ordering)

TIME COMPLEXITY: O(C) where C is the total length of all words combined
SPACE COMPLEXITY: O(1) or O(U) where U is the number of unique characters (at most 26)

SDE II INTERVIEW FOCUS:
- Constructing a graph from character ordering relationships
- Detecting invalid ordering scenarios
- Implementing efficient topological sort
- Handling edge cases (empty input, contradictory constraints)

VARIATIONS:
1. Find if a given ordering is valid for the alien language
2. Determine the minimum set of character pairs needed to derive the complete ordering
3. Handle non-English alphabets with a large number of characters
*/

#include <bits/stdc++.h>
using namespace std;

class AlienDictionary {
public:
    // APPROACH 1: DFS-based Topological Sort
    static string alienOrder_DFS(vector<string>& words) {
        // Build the graph and identify all unique characters
        unordered_map<char, unordered_set<char>> graph;
        unordered_set<char> chars;
        
        // First, add all characters to the character set
        for (const string& word : words) {
            for (char c : word) {
                chars.insert(c);
                graph[c]; // Initialize the adjacency list for each character
            }
        }
        
        // Build the graph by comparing adjacent words
        for (int i = 0; i < words.size() - 1; i++) {
            string word1 = words[i];
            string word2 = words[i + 1];
            
            // Check for invalid case: word1 is prefix of word2 and word1 is longer
            if (word1.size() > word2.size() && word1.substr(0, word2.size()) == word2) {
                return ""; // Invalid ordering
            }
            
            // Find the first differing character and add an edge
            for (int j = 0; j < min(word1.size(), word2.size()); j++) {
                if (word1[j] != word2[j]) {
                    graph[word1[j]].insert(word2[j]);
                    break; // Only the first difference matters
                }
            }
        }
        
        // Perform topological sort using DFS
        unordered_map<char, int> visited; // 0: unvisited, 1: visiting, 2: visited
        string result;
        
        for (char c : chars) {
            if (visited.find(c) == visited.end()) {
                if (hasCycle(graph, c, visited, result)) {
                    return ""; // Cycle detected, invalid ordering
                }
            }
        }
        
        // Reverse the result (DFS adds in reverse topological order)
        reverse(result.begin(), result.end());
        
        return result;
    }
    
private:
    // Helper function to detect cycles using DFS and build topological order
    static bool hasCycle(unordered_map<char, unordered_set<char>>& graph, char node,
                         unordered_map<char, int>& visited, string& result) {
        // Mark as visiting
        visited[node] = 1;
        
        // Visit all neighbors
        for (char neighbor : graph[node]) {
            if (visited.find(neighbor) == visited.end()) {
                if (hasCycle(graph, neighbor, visited, result)) {
                    return true;
                }
            } else if (visited[neighbor] == 1) {
                return true; // Cycle detected
            }
        }
        
        // Mark as visited
        visited[node] = 2;
        result.push_back(node);
        
        return false;
    }
    
public:
    // APPROACH 2: BFS-based Topological Sort (Kahn's Algorithm)
    static string alienOrder_BFS(vector<string>& words) {
        // Build the graph and identify all unique characters
        unordered_map<char, unordered_set<char>> graph;
        unordered_map<char, int> inDegree;
        
        // First, add all characters to the character set
        for (const string& word : words) {
            for (char c : word) {
                inDegree[c] = 0;
                graph[c]; // Initialize the adjacency list for each character
            }
        }
        
        // Build the graph by comparing adjacent words
        for (int i = 0; i < words.size() - 1; i++) {
            string word1 = words[i];
            string word2 = words[i + 1];
            
            // Check for invalid case: word1 is prefix of word2 and word1 is longer
            if (word1.size() > word2.size() && word1.substr(0, word2.size()) == word2) {
                return ""; // Invalid ordering
            }
            
            // Find the first differing character and add an edge
            bool foundDiff = false;
            for (int j = 0; j < min(word1.size(), word2.size()); j++) {
                if (word1[j] != word2[j]) {
                    // Only add the edge if it doesn't already exist
                    if (graph[word1[j]].count(word2[j]) == 0) {
                        graph[word1[j]].insert(word2[j]);
                        inDegree[word2[j]]++;
                    }
                    foundDiff = true;
                    break; // Only the first difference matters
                }
            }
        }
        
        // Perform topological sort using BFS
        queue<char> q;
        string result;
        
        // Start with characters that have no incoming edges
        for (const auto& [c, degree] : inDegree) {
            if (degree == 0) {
                q.push(c);
            }
        }
        
        // Process nodes in topological order
        while (!q.empty()) {
            char curr = q.front();
            q.pop();
            result.push_back(curr);
            
            // Update in-degrees of neighbors
            for (char neighbor : graph[curr]) {
                if (--inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // Check if all characters are included (no cycle)
        return result.size() == inDegree.size() ? result : "";
    }
    
    // VARIATION 1: Check if a given ordering is valid
    static bool isValidOrdering(vector<string>& words, string order) {
        // Create a map to store the position of each character in the order
        unordered_map<char, int> charPosition;
        for (int i = 0; i < order.size(); i++) {
            charPosition[order[i]] = i;
        }
        
        // Check if the words are in lexicographic order according to the given ordering
        for (int i = 0; i < words.size() - 1; i++) {
            string word1 = words[i];
            string word2 = words[i + 1];
            
            // Compare the two words
            int minLength = min(word1.size(), word2.size());
            for (int j = 0; j < minLength; j++) {
                if (word1[j] != word2[j]) {
                    // If the order is violated, return false
                    if (charPosition[word1[j]] > charPosition[word2[j]]) {
                        return false;
                    }
                    break; // Found a difference, move to the next pair of words
                }
            }
            
            // If word1 is a prefix of word2, it should come before word2
            if (word1.size() > word2.size() && word1.substr(0, word2.size()) == word2) {
                return false;
            }
        }
        
        return true;
    }
    
    // VARIATION 2: Find the minimum set of character pairs needed for ordering
    static vector<pair<char, char>> minConstraints(vector<string>& words) {
        // Build the graph
        unordered_map<char, unordered_set<char>> graph;
        unordered_set<char> chars;
        
        // First, add all characters to the character set
        for (const string& word : words) {
            for (char c : word) {
                chars.insert(c);
                graph[c]; // Initialize the adjacency list for each character
            }
        }
        
        // Collect all constraints (edges) from the words
        vector<pair<char, char>> allConstraints;
        for (int i = 0; i < words.size() - 1; i++) {
            string word1 = words[i];
            string word2 = words[i + 1];
            
            // Find the first differing character and add a constraint
            for (int j = 0; j < min(word1.size(), word2.size()); j++) {
                if (word1[j] != word2[j]) {
                    allConstraints.push_back({word1[j], word2[j]});
                    break; // Only the first difference matters
                }
            }
        }
        
        // Find the minimum set of constraints by removing redundant ones
        vector<pair<char, char>> minConstraints = allConstraints;
        for (int i = 0; i < allConstraints.size(); i++) {
            // Try removing this constraint
            auto temp = minConstraints;
            temp.erase(temp.begin() + i);
            
            // Check if the remaining constraints can still determine the same ordering
            unordered_map<char, unordered_set<char>> tempGraph;
            for (const auto& p : temp) {
                tempGraph[p.first].insert(p.second);
            }
            
            // Build the transitive closure of the graph
            for (char k : chars) {
                for (char i : chars) {
                    for (char j : chars) {
                        if (tempGraph[i].count(k) && tempGraph[k].count(j)) {
                            tempGraph[i].insert(j);
                        }
                    }
                }
            }
            
            // Check if the removed constraint is implied by others
            if (tempGraph[allConstraints[i].first].count(allConstraints[i].second)) {
                minConstraints = temp; // This constraint is redundant
            }
        }
        
        return minConstraints;
    }
    
    // VARIATION 3: Handle non-English alphabets with a large number of characters
    static string alienOrderLargeAlphabet(vector<string>& words, unordered_set<char> alphabet) {
        // Build the graph
        unordered_map<char, unordered_set<char>> graph;
        unordered_map<char, int> inDegree;
        
        // Initialize the graph with all characters in the alphabet
        for (char c : alphabet) {
            graph[c];
            inDegree[c] = 0;
        }
        
        // Build the graph by comparing adjacent words
        for (int i = 0; i < words.size() - 1; i++) {
            string word1 = words[i];
            string word2 = words[i + 1];
            
            // Check for invalid case: word1 is prefix of word2 and word1 is longer
            if (word1.size() > word2.size() && word1.substr(0, word2.size()) == word2) {
                return ""; // Invalid ordering
            }
            
            // Find the first differing character and add an edge
            bool foundDiff = false;
            for (int j = 0; j < min(word1.size(), word2.size()); j++) {
                if (word1[j] != word2[j]) {
                    if (graph[word1[j]].count(word2[j]) == 0) {
                        graph[word1[j]].insert(word2[j]);
                        inDegree[word2[j]]++;
                    }
                    foundDiff = true;
                    break; // Only the first difference matters
                }
            }
        }
        
        // Perform topological sort using BFS
        queue<char> q;
        string result;
        
        // Start with characters that have no incoming edges
        for (const auto& [c, degree] : inDegree) {
            if (degree == 0) {
                q.push(c);
            }
        }
        
        // Process nodes in topological order
        while (!q.empty()) {
            char curr = q.front();
            q.pop();
            result.push_back(curr);
            
            // Update in-degrees of neighbors
            for (char neighbor : graph[curr]) {
                if (--inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // Check if the result includes all characters from the alphabet
        return result.size() == alphabet.size() ? result : "";
    }
};

// Test cases
int main() {
    cout << "=== ALIEN DICTIONARY ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<string> words1 = {"wrt", "wrf", "er", "ett", "rftt"};
    
    cout << "Words: ";
    for (const string& word : words1) {
        cout << word << " ";
    }
    cout << endl;
    
    string order1_dfs = AlienDictionary::alienOrder_DFS(words1);
    cout << "Character Order (DFS): " << order1_dfs << endl;
    
    string order1_bfs = AlienDictionary::alienOrder_BFS(words1);
    cout << "Character Order (BFS): " << order1_bfs << endl;
    
    cout << "Is Valid Order: " << (AlienDictionary::isValidOrdering(words1, order1_dfs) ? "Yes" : "No") << endl;
    
    // Test Case 2: Simple two-character example
    cout << "\nTest Case 2: Simple two-character example\n";
    vector<string> words2 = {"z", "x"};
    
    cout << "Words: ";
    for (const string& word : words2) {
        cout << word << " ";
    }
    cout << endl;
    
    string order2 = AlienDictionary::alienOrder_BFS(words2);
    cout << "Character Order: " << order2 << endl;
    
    // Test Case 3: Invalid ordering
    cout << "\nTest Case 3: Invalid ordering\n";
    vector<string> words3 = {"z", "x", "z"};
    
    cout << "Words: ";
    for (const string& word : words3) {
        cout << word << " ";
    }
    cout << endl;
    
    string order3 = AlienDictionary::alienOrder_BFS(words3);
    cout << "Character Order: " << (order3.empty() ? "Invalid Ordering" : order3) << endl;
    
    // Test Case 4: Longer example
    cout << "\nTest Case 4: Longer example\n";
    vector<string> words4 = {"abc", "ab", "bcd", "bce", "bd"};
    
    cout << "Words: ";
    for (const string& word : words4) {
        cout << word << " ";
    }
    cout << endl;
    
    string order4 = AlienDictionary::alienOrder_BFS(words4);
    if (order4.empty()) {
        cout << "Character Order: Invalid Ordering" << endl;
    } else {
        cout << "Character Order: " << order4 << endl;
    }
    
    // Test Case 5: Minimum constraints
    cout << "\nTest Case 5: Minimum constraints\n";
    vector<string> words5 = {"abc", "acb", "bac", "bca", "cab", "cba"};
    
    cout << "Words: ";
    for (const string& word : words5) {
        cout << word << " ";
    }
    cout << endl;
    
    vector<pair<char, char>> minConstraints = AlienDictionary::minConstraints(words5);
    cout << "Minimum Constraints: ";
    for (const auto& [first, second] : minConstraints) {
        cout << "(" << first << "," << second << ") ";
    }
    cout << endl;
    
    // Test Case 6: Larger alphabet
    cout << "\nTest Case 6: Larger alphabet\n";
    vector<string> words6 = {"hello", "world", "zebra"};
    unordered_set<char> alphabet = {'a', 'b', 'c', 'd', 'e', 'h', 'l', 'o', 'r', 'w', 'z'};
    
    cout << "Words: ";
    for (const string& word : words6) {
        cout << word << " ";
    }
    cout << endl;
    
    cout << "Alphabet: ";
    for (char c : alphabet) {
        cout << c << " ";
    }
    cout << endl;
    
    string order6 = AlienDictionary::alienOrderLargeAlphabet(words6, alphabet);
    cout << "Character Order: " << (order6.empty() ? "Invalid Ordering" : order6) << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Analysis:
   - The alien dictionary problem involves deriving character ordering from lexicographically sorted words
   - It requires identifying relationships between characters and constructing a directed graph
   - Topological sort is used to find the ordering of characters

2. Approach Comparison:
   - DFS-based approach: Easier to detect cycles, slightly more complex implementation
   - BFS-based approach (Kahn's algorithm): Naturally builds the ordering, easier to check for invalid cases
   - Both approaches have O(C) time complexity, where C is the total length of all words

3. Edge Cases:
   - Empty word list: Return all characters in any order
   - Single character words: Only relationships between first characters can be determined
   - Prefix cases: If word1 is a prefix of word2, word1 should come before word2
   - Conflicting constraints: Should detect and return an empty string
   - Missing characters: Characters not involved in any comparison should still be included

4. Optimization Techniques:
   - Early termination on detecting cycles or invalid cases
   - Only comparing the first differing character between adjacent words
   - Using sets to avoid duplicate edges in the graph

5. Real-world Applications:
   - Language processing and linguistics
   - Sorting in custom collation orders
   - Determining dependencies in build systems
   - Scheduling tasks with complex constraints

COMMON MISTAKES TO AVOID:
1. Not checking for the prefix case (when a longer word is a prefix of a shorter word)
2. Incorrectly building the graph (adding edges in the wrong direction)
3. Not detecting cycles in the graph (invalid ordering)
4. Not including all characters in the result (some may not participate in comparisons)
5. Only considering adjacent words and missing transitive relationships

RELATED PROBLEMS:
1. Course Schedule I & II (topological sort with cycle detection)
2. Find Eventual Safe States (identifying nodes that lead to terminal nodes)
3. Sequence Reconstruction (checking if a sequence can be uniquely reconstructed)
4. Parallel Courses (minimum time to finish courses with prerequisites)
5. Minimum Height Trees (finding nodes that can be roots with min height)

REAL-WORLD APPLICATIONS:
1. Natural Language Processing: Determining character or word orderings in languages
2. Build Systems: Resolving dependencies in software packages
3. Task Scheduling: Planning execution order with constraints
4. Compiler Design: Determining evaluation order of expressions
5. Database Systems: Implementing custom collation for string sorting
*/
