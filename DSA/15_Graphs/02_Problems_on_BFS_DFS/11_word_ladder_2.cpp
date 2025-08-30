/*
PROBLEM: Word Ladder II
DIFFICULTY: Hard
COMPANIES: Google, Amazon, Facebook, Microsoft, LinkedIn, Uber
LEETCODE: https://leetcode.com/problems/word-ladder-ii/

PROBLEM STATEMENT:
A transformation sequence from word beginWord to word endWord using a dictionary wordList is a
sequence of words beginWord -> s1 -> s2 -> ... -> sk such that:

1. Every adjacent pair of words differs by a single letter.
2. Every si for 1 <= i <= k is in wordList. Note that beginWord does not need to be in wordList.
3. sk == endWord

Given two words, beginWord and endWord, and a dictionary wordList, return all the shortest 
transformation sequences from beginWord to endWord. If there is no such sequence, return an empty list.

Example 1:
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: [["hit","hot","dot","dog","cog"],["hit","hot","lot","log","cog"]]
Explanation: There are 2 shortest transformation sequences:
"hit" -> "hot" -> "dot" -> "dog" -> "cog"
"hit" -> "hot" -> "lot" -> "log" -> "cog"

Example 2:
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: []
Explanation: The endWord "cog" is not in wordList, so no solution exists.

APPROACH & INTUITION:
This problem is an extension of Word Ladder I, but instead of finding just the length of the shortest path,
we need to find all the shortest paths.

We'll use a combination of BFS and DFS:
1. BFS to find the shortest paths and build a graph of parent-child relationships
2. DFS to reconstruct all possible paths from the graph

TIME COMPLEXITY: O(N * M²) for BFS + O(K) for path reconstruction, where:
- N is the number of words in wordList
- M is the length of each word
- K is the number of shortest paths (could be exponential in worst case)
SPACE COMPLEXITY: O(N * M²) for the graph and paths

SDE II INTERVIEW FOCUS:
- Using BFS to find shortest paths in an implicit graph
- Efficiently building a parent-child graph during BFS
- DFS for path reconstruction (backtracking)
- Edge case handling
- Memory optimization techniques

VARIATIONS:
1. Find the K most efficient paths (not just the shortest)
2. Find paths with exactly K transformations
3. Find paths with constraints on which letters can be changed
*/

#include <bits/stdc++.h>
using namespace std;

class WordLadderII {
public:
    // APPROACH 1: BFS + DFS (Standard Solution)
    static vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return {};
        }
        
        // Initialize result
        vector<vector<string>> result;
        
        // BFS to find shortest paths
        unordered_map<string, int> distance; // Store the distance from beginWord
        unordered_map<string, vector<string>> parents; // Store parent words for each word
        
        // Queue for BFS
        queue<string> q;
        q.push(beginWord);
        distance[beginWord] = 0;
        
        bool found = false;
        int minDistance = INT_MAX;
        
        // BFS
        while (!q.empty() && !found) {
            int levelSize = q.size();
            bool levelFound = false;
            
            // Process all words at current level
            for (int i = 0; i < levelSize; i++) {
                string currentWord = q.front();
                q.pop();
                
                int currentDistance = distance[currentWord];
                
                // If we've already found the endWord and this path is longer, skip
                if (currentDistance > minDistance) continue;
                
                // Try all possible one-letter transformations
                for (int j = 0; j < currentWord.length(); j++) {
                    string word = currentWord;
                    
                    // Try changing each character to 'a' through 'z'
                    for (char c = 'a'; c <= 'z'; c++) {
                        word[j] = c;
                        
                        // If the word exists in the dictionary
                        if (wordSet.find(word) != wordSet.end()) {
                            // If it's the first time we see this word or it's at the same level
                            if (distance.find(word) == distance.end() || 
                                distance[word] == currentDistance + 1) {
                                
                                // Add the current word as a parent
                                parents[word].push_back(currentWord);
                                
                                // If we haven't visited this word yet
                                if (distance.find(word) == distance.end()) {
                                    distance[word] = currentDistance + 1;
                                    
                                    // If we found the endWord
                                    if (word == endWord) {
                                        found = true;
                                        levelFound = true;
                                        minDistance = currentDistance + 1;
                                    } else {
                                        q.push(word);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            
            // If we found the endWord on this level, stop BFS
            if (levelFound) break;
        }
        
        // Backtrack to find all paths
        if (found) {
            vector<string> path;
            path.push_back(endWord);
            backtrack(result, path, parents, beginWord, endWord);
        }
        
        return result;
    }
    
private:
    // Helper function to backtrack and find all paths
    static void backtrack(vector<vector<string>>& result, vector<string>& path, 
                         unordered_map<string, vector<string>>& parents, 
                         const string& beginWord, const string& currentWord) {
        // If we reached the beginWord, we found a path
        if (currentWord == beginWord) {
            vector<string> completePath = path;
            reverse(completePath.begin(), completePath.end());
            result.push_back(completePath);
            return;
        }
        
        // Try all parent words
        for (const string& parent : parents[currentWord]) {
            path.push_back(parent);
            backtrack(result, path, parents, beginWord, parent);
            path.pop_back();
        }
    }
    
public:
    // APPROACH 2: Optimized BFS + DFS (using word patterns for faster adjacency checks)
    static vector<vector<string>> findLaddersOptimized(string beginWord, string endWord, vector<string>& wordList) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return {};
        }
        
        // Add beginWord to wordSet
        wordSet.insert(beginWord);
        
        // Build pattern-to-words map for faster adjacency checks
        unordered_map<string, vector<string>> patternToWords;
        for (const string& word : wordSet) {
            for (int i = 0; i < word.length(); i++) {
                string pattern = word.substr(0, i) + "*" + word.substr(i + 1);
                patternToWords[pattern].push_back(word);
            }
        }
        
        // Initialize result and other data structures
        vector<vector<string>> result;
        unordered_map<string, vector<string>> adjList;
        unordered_map<string, int> distance;
        
        // BFS to build adjacency list and find shortest paths
        queue<string> q;
        q.push(beginWord);
        distance[beginWord] = 0;
        
        bool found = false;
        int minDistance = INT_MAX;
        
        // BFS
        while (!q.empty() && !found) {
            int levelSize = q.size();
            bool levelFound = false;
            
            // Process all words at current level
            for (int i = 0; i < levelSize; i++) {
                string currentWord = q.front();
                q.pop();
                
                int currentDistance = distance[currentWord];
                
                // If we've already found the endWord and this path is longer, skip
                if (currentDistance > minDistance) continue;
                
                // Find adjacent words using patterns
                for (int j = 0; j < currentWord.length(); j++) {
                    string pattern = currentWord.substr(0, j) + "*" + currentWord.substr(j + 1);
                    
                    for (const string& neighbor : patternToWords[pattern]) {
                        // Skip self
                        if (neighbor == currentWord) continue;
                        
                        // If it's the first time we see this word or it's at the same level
                        if (distance.find(neighbor) == distance.end() || 
                            distance[neighbor] == currentDistance + 1) {
                            
                            // Add edge to adjacency list
                            adjList[neighbor].push_back(currentWord);
                            
                            // If we haven't visited this word yet
                            if (distance.find(neighbor) == distance.end()) {
                                distance[neighbor] = currentDistance + 1;
                                
                                // If we found the endWord
                                if (neighbor == endWord) {
                                    found = true;
                                    levelFound = true;
                                    minDistance = currentDistance + 1;
                                } else {
                                    q.push(neighbor);
                                }
                            }
                        }
                    }
                }
            }
            
            // If we found the endWord on this level, stop BFS
            if (levelFound) break;
        }
        
        // Backtrack to find all paths
        if (found) {
            vector<string> path;
            path.push_back(endWord);
            backtrackOptimized(result, path, adjList, beginWord, endWord);
        }
        
        return result;
    }
    
private:
    // Helper function for optimized backtracking
    static void backtrackOptimized(vector<vector<string>>& result, vector<string>& path, 
                                 unordered_map<string, vector<string>>& adjList, 
                                 const string& beginWord, const string& currentWord) {
        // If we reached the beginWord, we found a path
        if (currentWord == beginWord) {
            vector<string> completePath = path;
            reverse(completePath.begin(), completePath.end());
            result.push_back(completePath);
            return;
        }
        
        // Try all adjacent words
        for (const string& neighbor : adjList[currentWord]) {
            path.push_back(neighbor);
            backtrackOptimized(result, path, adjList, beginWord, neighbor);
            path.pop_back();
        }
    }
    
public:
    // APPROACH 3: Bidirectional BFS + DFS
    static vector<vector<string>> findLaddersBidirectional(string beginWord, string endWord, vector<string>& wordList) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return {};
        }
        
        // Initialize result and adjacency list
        vector<vector<string>> result;
        unordered_map<string, vector<string>> adjList;
        
        // Initialize sets for bidirectional BFS
        unordered_set<string> forward = {beginWord};
        unordered_set<string> backward = {endWord};
        unordered_set<string> visited;
        
        // Flag to indicate if we've found a path
        bool found = false;
        
        // Bidirectional BFS to build adjacency list
        while (!forward.empty() && !backward.empty() && !found) {
            // Always expand the smaller set
            if (forward.size() > backward.size()) {
                swap(forward, backward);
            }
            
            unordered_set<string> nextLevel;
            visited.insert(forward.begin(), forward.end());
            
            for (const string& currentWord : forward) {
                // Try all possible one-letter transformations
                for (int j = 0; j < currentWord.length(); j++) {
                    string word = currentWord;
                    
                    for (char c = 'a'; c <= 'z'; c++) {
                        word[j] = c;
                        
                        // If the word exists in the dictionary
                        if (wordSet.find(word) != wordSet.end()) {
                            // If the word is in the other direction's set, we've found a path
                            if (backward.find(word) != backward.end()) {
                                found = true;
                                adjList[currentWord].push_back(word);
                                adjList[word].push_back(currentWord);
                            }
                            // If the word hasn't been visited yet
                            else if (visited.find(word) == visited.end()) {
                                nextLevel.insert(word);
                                adjList[currentWord].push_back(word);
                                adjList[word].push_back(currentWord);
                            }
                        }
                    }
                }
            }
            
            forward = nextLevel;
            
            // If we've found a path, no need to continue BFS
            if (found) break;
        }
        
        // Backtrack to find all paths
        if (found) {
            vector<string> path;
            path.push_back(beginWord);
            unordered_set<string> visitedDFS;
            backtrackBidirectional(result, path, adjList, beginWord, endWord, visitedDFS);
        }
        
        return result;
    }
    
private:
    // Helper function for bidirectional backtracking
    static void backtrackBidirectional(vector<vector<string>>& result, vector<string>& path, 
                                     unordered_map<string, vector<string>>& adjList, 
                                     const string& beginWord, const string& endWord,
                                     unordered_set<string>& visited) {
        // Get the current word (last in the path)
        string currentWord = path.back();
        
        // If we reached the endWord, we found a path
        if (currentWord == endWord) {
            result.push_back(path);
            return;
        }
        
        // Mark as visited to avoid cycles
        visited.insert(currentWord);
        
        // Try all adjacent words
        for (const string& neighbor : adjList[currentWord]) {
            if (visited.find(neighbor) == visited.end()) {
                path.push_back(neighbor);
                backtrackBidirectional(result, path, adjList, beginWord, endWord, visited);
                path.pop_back();
            }
        }
        
        // Backtrack: mark as unvisited
        visited.erase(currentWord);
    }
    
public:
    // VARIATION 1: Find exactly K transformations
    static vector<vector<string>> findLaddersExactK(string beginWord, string endWord, vector<string>& wordList, int k) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return {};
        }
        
        // Initialize result
        vector<vector<string>> result;
        
        // BFS to find paths with exactly k transformations
        queue<pair<string, vector<string>>> q; // {word, path so far}
        q.push({beginWord, {beginWord}});
        
        // Keep track of visited words at each level to avoid cycles
        vector<unordered_set<string>> visitedAtLevel(k + 1);
        visitedAtLevel[0].insert(beginWord);
        
        int level = 0;
        
        // BFS
        while (!q.empty() && level < k) {
            int levelSize = q.size();
            level++;
            
            for (int i = 0; i < levelSize; i++) {
                auto [currentWord, currentPath] = q.front();
                q.pop();
                
                // Try all possible one-letter transformations
                for (int j = 0; j < currentWord.length(); j++) {
                    string word = currentWord;
                    
                    for (char c = 'a'; c <= 'z'; c++) {
                        word[j] = c;
                        
                        // If the word exists in the dictionary and hasn't been visited at this level
                        if (wordSet.find(word) != wordSet.end() && 
                            visitedAtLevel[level].find(word) == visitedAtLevel[level].end()) {
                            
                            // Mark as visited at this level
                            visitedAtLevel[level].insert(word);
                            
                            // Create a new path
                            vector<string> newPath = currentPath;
                            newPath.push_back(word);
                            
                            // If we've reached the k-th level and found endWord
                            if (level == k && word == endWord) {
                                result.push_back(newPath);
                            }
                            // Otherwise, continue BFS
                            else if (level < k) {
                                q.push({word, newPath});
                            }
                        }
                    }
                }
            }
        }
        
        return result;
    }
    
    // VARIATION 2: Find paths with constraints on which letters can be changed
    static vector<vector<string>> findLaddersWithConstraints(
        string beginWord, string endWord, vector<string>& wordList, 
        vector<int> allowedPositions) {
        
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return {};
        }
        
        // Initialize result
        vector<vector<string>> result;
        
        // BFS to find shortest paths
        unordered_map<string, vector<string>> parents;
        queue<string> q;
        q.push(beginWord);
        
        unordered_set<string> visited;
        visited.insert(beginWord);
        
        bool found = false;
        
        // BFS
        while (!q.empty() && !found) {
            int levelSize = q.size();
            
            // For backtracking, we need to know which words were visited at this level
            unordered_set<string> levelVisited;
            
            for (int i = 0; i < levelSize; i++) {
                string currentWord = q.front();
                q.pop();
                
                // Try transformations only at allowed positions
                for (int pos : allowedPositions) {
                    if (pos < 0 || pos >= currentWord.length()) continue;
                    
                    char originalChar = currentWord[pos];
                    
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == originalChar) continue;
                        
                        string word = currentWord;
                        word[pos] = c;
                        
                        // If the word exists in the dictionary and hasn't been visited
                        if (wordSet.find(word) != wordSet.end() && 
                            visited.find(word) == visited.end()) {
                            
                            // Add parent for backtracking
                            parents[word].push_back(currentWord);
                            
                            // If this is the endWord, mark as found
                            if (word == endWord) {
                                found = true;
                            }
                            
                            // Mark as visited for this level
                            if (levelVisited.find(word) == levelVisited.end()) {
                                levelVisited.insert(word);
                                q.push(word);
                            }
                        }
                    }
                }
            }
            
            // Add all words visited at this level to the global visited set
            visited.insert(levelVisited.begin(), levelVisited.end());
            
            // If we found the endWord, no need to continue BFS
            if (found) break;
        }
        
        // Backtrack to find all paths
        if (found) {
            vector<string> path;
            path.push_back(endWord);
            backtrack(result, path, parents, beginWord, endWord);
        }
        
        return result;
    }
};

// Test cases
int main() {
    cout << "=== WORD LADDER II ===\n\n";
    
    // Test Case 1: Standard example
    cout << "Test Case 1: Standard Example\n";
    string beginWord1 = "hit";
    string endWord1 = "cog";
    vector<string> wordList1 = {"hot", "dot", "dog", "lot", "log", "cog"};
    
    cout << "Begin Word: " << beginWord1 << "\n";
    cout << "End Word: " << endWord1 << "\n";
    cout << "Word List: ";
    for (const string& word : wordList1) {
        cout << word << " ";
    }
    cout << "\n\n";
    
    cout << "All Shortest Transformation Sequences (Standard):\n";
    auto result1 = WordLadderII::findLadders(beginWord1, endWord1, wordList1);
    for (const auto& path : result1) {
        for (const string& word : path) {
            cout << word << " -> ";
        }
        cout << "END\n";
    }
    
    cout << "\nAll Shortest Transformation Sequences (Optimized):\n";
    auto result1b = WordLadderII::findLaddersOptimized(beginWord1, endWord1, wordList1);
    for (const auto& path : result1b) {
        for (const string& word : path) {
            cout << word << " -> ";
        }
        cout << "END\n";
    }
    
    cout << "\nAll Shortest Transformation Sequences (Bidirectional):\n";
    auto result1c = WordLadderII::findLaddersBidirectional(beginWord1, endWord1, wordList1);
    for (const auto& path : result1c) {
        for (const string& word : path) {
            cout << word << " -> ";
        }
        cout << "END\n";
    }
    
    // Test Case 2: No transformation possible
    cout << "\nTest Case 2: No Transformation Possible\n";
    string beginWord2 = "hit";
    string endWord2 = "cog";
    vector<string> wordList2 = {"hot", "dot", "dog", "lot", "log"}; // No "cog"
    
    cout << "Begin Word: " << beginWord2 << "\n";
    cout << "End Word: " << endWord2 << "\n";
    cout << "Word List: ";
    for (const string& word : wordList2) {
        cout << word << " ";
    }
    cout << "\n\n";
    
    cout << "All Shortest Transformation Sequences:\n";
    auto result2 = WordLadderII::findLadders(beginWord2, endWord2, wordList2);
    if (result2.empty()) {
        cout << "No solution exists.\n";
    }
    
    // Test Case 3: Find sequences with exactly K transformations
    cout << "\nTest Case 3: Exactly 3 Transformations\n";
    string beginWord3 = "hit";
    string endWord3 = "cog";
    vector<string> wordList3 = {"hot", "dot", "dog", "lot", "log", "cog"};
    
    cout << "Begin Word: " << beginWord3 << "\n";
    cout << "End Word: " << endWord3 << "\n";
    cout << "Word List: ";
    for (const string& word : wordList3) {
        cout << word << " ";
    }
    cout << "\n\n";
    
    cout << "Transformation Sequences with Exactly 3 Changes:\n";
    auto result3 = WordLadderII::findLaddersExactK(beginWord3, endWord3, wordList3, 3);
    for (const auto& path : result3) {
        for (const string& word : path) {
            cout << word << " -> ";
        }
        cout << "END\n";
    }
    
    // Test Case 4: Find sequences with constraints on which letters can be changed
    cout << "\nTest Case 4: Constrained Positions (only change positions 0 and 2)\n";
    string beginWord4 = "hit";
    string endWord4 = "cog";
    vector<string> wordList4 = {"hot", "dot", "dog", "lot", "log", "cog"};
    vector<int> allowedPositions = {0, 2};
    
    cout << "Begin Word: " << beginWord4 << "\n";
    cout << "End Word: " << endWord4 << "\n";
    cout << "Word List: ";
    for (const string& word : wordList4) {
        cout << word << " ";
    }
    cout << "\nAllowed Positions: ";
    for (int pos : allowedPositions) {
        cout << pos << " ";
    }
    cout << "\n\n";
    
    cout << "Transformation Sequences with Constrained Positions:\n";
    auto result4 = WordLadderII::findLaddersWithConstraints(beginWord4, endWord4, wordList4, allowedPositions);
    if (result4.empty()) {
        cout << "No solution exists with the given constraints.\n";
    } else {
        for (const auto& path : result4) {
            for (const string& word : path) {
                cout << word << " -> ";
            }
            cout << "END\n";
        }
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Complexity:
   - This is an extension of Word Ladder I, but much more challenging
   - We need to find all shortest paths, not just the length of the shortest path
   - The solution requires a combination of BFS (to find shortest paths) and DFS (to reconstruct paths)

2. Time Complexity Analysis:
   - BFS phase: O(N * M²) where N is the number of words and M is the length of each word
   - DFS phase: O(K) where K is the number of paths (could be exponential in worst case)
   - Overall: O(N * M² + K)

3. Space Complexity:
   - O(N * M²) for the graph/adjacency list
   - O(K) for storing all paths
   - Additional space for the queue, visited sets, etc.

4. Optimization Techniques:
   - Pattern-based adjacency computation (using "*" wildcards)
   - Bidirectional BFS to reduce search space
   - Level-by-level BFS to ensure finding the shortest paths
   - Early termination when the endWord is found

5. Common Edge Cases and Challenges:
   - No path exists between beginWord and endWord
   - Multiple paths with the same length
   - Large wordList with many possible paths
   - Memory consumption for storing all paths

COMMON MISTAKES TO AVOID:
1. Performing only BFS or only DFS (need both for this problem)
2. Not terminating BFS after finding the endWord at a certain level
3. Incorrectly building the parent-child relationships
4. Memory overflow due to exponential number of paths
5. Inefficient adjacency computation
6. Not considering edge cases like empty wordList or missing endWord

RELATED PROBLEMS:
1. Word Ladder I (finding shortest path length)
2. All Paths From Source to Target
3. Shortest Path in Binary Matrix
4. Open the Lock
5. Minimum Genetic Mutation

REAL-WORLD APPLICATIONS:
1. Natural Language Processing: Finding semantic bridges between words
2. Bioinformatics: Finding mutation pathways in DNA sequences
3. Network Routing: Finding all optimal paths between nodes
4. Social Network Analysis: Identifying relationship chains
5. Game AI: Pathfinding with multiple optimal solutions
*/
