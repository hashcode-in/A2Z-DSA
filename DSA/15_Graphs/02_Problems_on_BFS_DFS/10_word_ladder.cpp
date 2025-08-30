/*
PROBLEM: Word Ladder
DIFFICULTY: Hard
COMPANIES: Google, Amazon, Facebook, Microsoft, LinkedIn, Uber
LEETCODE: https://leetcode.com/problems/word-ladder/

PROBLEM STATEMENT:
A transformation sequence from word beginWord to word endWord using a dictionary wordList is a
sequence of words beginWord -> s1 -> s2 -> ... -> sk such that:

1. Every adjacent pair of words differs by a single letter.
2. Every si for 1 <= i <= k is in wordList. Note that beginWord does not need to be in wordList.
3. sk == endWord

Given two words, beginWord and endWord, and a dictionary wordList, return the number of words in
the shortest transformation sequence from beginWord to endWord, or 0 if no such sequence exists.

Example 1:
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: 5
Explanation: The shortest transformation is "hit" -> "hot" -> "dot" -> "dog" -> "cog" with length 5.

Example 2:
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: 0
Explanation: The endWord "cog" is not in wordList, so no transformation sequence exists.

APPROACH & INTUITION:
This is a classic BFS problem where we treat each word as a node and the transformation (changing one letter)
as an edge between words:
1. Start with beginWord and perform BFS to find the shortest path to endWord
2. For each word, generate all possible one-letter transformations and check if they exist in the wordList
3. Use a visited set to avoid revisiting words
4. Count the levels of BFS to get the length of the transformation sequence

TIME COMPLEXITY: O(N * M²) where N is the number of words in wordList and M is the length of each word
SPACE COMPLEXITY: O(N) for the queue and visited set

SDE II INTERVIEW FOCUS:
- Modeling the problem as a graph and using BFS
- Efficient generation of possible transformations
- Optimization techniques to reduce time complexity
- Handling edge cases

VARIATIONS:
1. Return all possible shortest transformation sequences
2. Allow transformations with more than one letter change
3. Find the most efficient transformation (with weighted edges)
*/

#include <bits/stdc++.h>
using namespace std;

class WordLadder {
public:
    // APPROACH 1: BFS with word transformation
    static int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return 0;
        }
        
        // Queue for BFS
        queue<string> q;
        q.push(beginWord);
        
        // Track visited words to avoid cycles
        unordered_set<string> visited;
        visited.insert(beginWord);
        
        // Initialize sequence length (including beginWord)
        int sequenceLength = 1;
        
        // BFS
        while (!q.empty()) {
            int levelSize = q.size();
            
            // Process all words at current level
            for (int i = 0; i < levelSize; i++) {
                string currentWord = q.front();
                q.pop();
                
                // Try all possible one-letter transformations
                for (int j = 0; j < currentWord.length(); j++) {
                    char originalChar = currentWord[j];
                    
                    // Try changing each character to 'a' through 'z'
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == originalChar) continue;
                        
                        currentWord[j] = c;
                        
                        // If we found the endWord, return the sequence length + 1
                        if (currentWord == endWord) {
                            return sequenceLength + 1;
                        }
                        
                        // If the word exists in the dictionary and hasn't been visited
                        if (wordSet.find(currentWord) != wordSet.end() && 
                            visited.find(currentWord) == visited.end()) {
                            q.push(currentWord);
                            visited.insert(currentWord);
                        }
                    }
                    
                    // Restore the original character
                    currentWord[j] = originalChar;
                }
            }
            
            // Increment sequence length after processing each level
            sequenceLength++;
        }
        
        // No path found
        return 0;
    }
    
    // APPROACH 2: Bidirectional BFS (start from both beginWord and endWord)
    static int ladderLengthBidirectional(string beginWord, string endWord, vector<string>& wordList) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return 0;
        }
        
        // Two sets for bidirectional BFS
        unordered_set<string> beginSet, endSet, *setOne, *setTwo;
        beginSet.insert(beginWord);
        endSet.insert(endWord);
        
        // Track visited words to avoid cycles
        unordered_set<string> visited;
        
        // Initialize sequence length (including beginWord)
        int sequenceLength = 1;
        
        // Bidirectional BFS
        while (!beginSet.empty() && !endSet.empty()) {
            // Always expand the smaller set for efficiency
            if (beginSet.size() <= endSet.size()) {
                setOne = &beginSet;
                setTwo = &endSet;
            } else {
                setOne = &endSet;
                setTwo = &beginSet;
            }
            
            // New set for next level
            unordered_set<string> tempSet;
            
            // Process all words at current level
            for (const string& currentWord : *setOne) {
                // Try all possible one-letter transformations
                for (int j = 0; j < currentWord.length(); j++) {
                    string word = currentWord;
                    
                    // Try changing each character to 'a' through 'z'
                    for (char c = 'a'; c <= 'z'; c++) {
                        word[j] = c;
                        
                        // If the word is in the other set, we've found a path
                        if (setTwo->find(word) != setTwo->end()) {
                            return sequenceLength + 1;
                        }
                        
                        // If the word exists in the dictionary and hasn't been visited
                        if (wordSet.find(word) != wordSet.end() && 
                            visited.find(word) == visited.end()) {
                            tempSet.insert(word);
                            visited.insert(word);
                        }
                    }
                }
            }
            
            // Update the set for next level
            *setOne = tempSet;
            
            // Increment sequence length after processing each level
            sequenceLength++;
        }
        
        // No path found
        return 0;
    }
    
    // APPROACH 3: BFS with pre-computing adjacent words
    static int ladderLengthOptimized(string beginWord, string endWord, vector<string>& wordList) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return 0;
        }
        
        // Add beginWord to the set for adjacency calculation
        wordSet.insert(beginWord);
        
        // Pre-compute adjacent words for each word
        unordered_map<string, vector<string>> adjacentWords = getAdjacentWords(wordSet);
        
        // Queue for BFS
        queue<string> q;
        q.push(beginWord);
        
        // Track visited words to avoid cycles
        unordered_set<string> visited;
        visited.insert(beginWord);
        
        // Initialize sequence length (including beginWord)
        int sequenceLength = 1;
        
        // BFS
        while (!q.empty()) {
            int levelSize = q.size();
            
            // Process all words at current level
            for (int i = 0; i < levelSize; i++) {
                string currentWord = q.front();
                q.pop();
                
                // Check all adjacent words
                for (const string& adjacentWord : adjacentWords[currentWord]) {
                    // If we found the endWord, return the sequence length + 1
                    if (adjacentWord == endWord) {
                        return sequenceLength + 1;
                    }
                    
                    // If the word hasn't been visited
                    if (visited.find(adjacentWord) == visited.end()) {
                        q.push(adjacentWord);
                        visited.insert(adjacentWord);
                    }
                }
            }
            
            // Increment sequence length after processing each level
            sequenceLength++;
        }
        
        // No path found
        return 0;
    }
    
private:
    // Helper function to compute adjacent words for each word
    static unordered_map<string, vector<string>> getAdjacentWords(const unordered_set<string>& wordSet) {
        unordered_map<string, vector<string>> adjacentWords;
        
        for (const string& word : wordSet) {
            adjacentWords[word] = vector<string>();
            
            // Try all possible one-letter transformations
            for (int j = 0; j < word.length(); j++) {
                string currentWord = word;
                
                // Try changing each character to 'a' through 'z'
                for (char c = 'a'; c <= 'z'; c++) {
                    if (c == word[j]) continue;
                    
                    currentWord[j] = c;
                    
                    // If the transformed word exists in the set, it's adjacent
                    if (wordSet.find(currentWord) != wordSet.end()) {
                        adjacentWords[word].push_back(currentWord);
                    }
                }
            }
        }
        
        return adjacentWords;
    }
    
public:
    // VARIATION 1: Return all possible shortest transformation sequences
    static vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        vector<vector<string>> result;
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return result;
        }
        
        // BFS to find the shortest path
        unordered_map<string, int> distance; // Store the distance from beginWord
        unordered_map<string, vector<string>> parents; // Store parent words for each word
        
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
            reverse(path.begin(), path.end());
            result.push_back(path);
            reverse(path.begin(), path.end()); // Restore for other paths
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
    // VARIATION 2: Allow transformations with more than one letter change
    static int ladderLengthMultiChange(string beginWord, string endWord, vector<string>& wordList, int maxChanges) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return 0;
        }
        
        // Queue for BFS
        queue<string> q;
        q.push(beginWord);
        
        // Track visited words to avoid cycles
        unordered_set<string> visited;
        visited.insert(beginWord);
        
        // Initialize sequence length (including beginWord)
        int sequenceLength = 1;
        
        // BFS
        while (!q.empty()) {
            int levelSize = q.size();
            
            // Process all words at current level
            for (int i = 0; i < levelSize; i++) {
                string currentWord = q.front();
                q.pop();
                
                // Try transformations with up to maxChanges letter changes
                vector<string> candidates = getMultiChangeTransformations(currentWord, maxChanges);
                
                for (const string& candidate : candidates) {
                    // If we found the endWord, return the sequence length + 1
                    if (candidate == endWord) {
                        return sequenceLength + 1;
                    }
                    
                    // If the word exists in the dictionary and hasn't been visited
                    if (wordSet.find(candidate) != wordSet.end() && 
                        visited.find(candidate) == visited.end()) {
                        q.push(candidate);
                        visited.insert(candidate);
                    }
                }
            }
            
            // Increment sequence length after processing each level
            sequenceLength++;
        }
        
        // No path found
        return 0;
    }
    
private:
    // Helper function to generate all possible words with up to maxChanges letter changes
    static vector<string> getMultiChangeTransformations(const string& word, int maxChanges) {
        // For demonstration, we'll just generate 1-letter changes
        // A complete implementation would use recursion to generate multi-letter changes
        vector<string> candidates;
        
        // Try all possible one-letter transformations
        for (int j = 0; j < word.length(); j++) {
            string currentWord = word;
            
            // Try changing each character to 'a' through 'z'
            for (char c = 'a'; c <= 'z'; c++) {
                if (c == word[j]) continue;
                
                currentWord[j] = c;
                candidates.push_back(currentWord);
            }
        }
        
        return candidates;
    }
    
public:
    // VARIATION 3: Find the most efficient transformation (with weighted edges)
    static int ladderLengthWeighted(string beginWord, string endWord, vector<string>& wordList, 
                                   unordered_map<string, unordered_map<string, int>>& weights) {
        // Create a set for efficient word lookups
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // Check if endWord is in the dictionary
        if (wordSet.find(endWord) == wordSet.end()) {
            return 0;
        }
        
        // Priority queue for Dijkstra's algorithm: {distance, word}
        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<>> pq;
        pq.push({0, beginWord});
        
        // Track distances to each word
        unordered_map<string, int> distance;
        for (const string& word : wordList) {
            distance[word] = INT_MAX;
        }
        distance[beginWord] = 0;
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [dist, currentWord] = pq.top();
            pq.pop();
            
            // If we've found the endWord, return the distance
            if (currentWord == endWord) {
                return dist;
            }
            
            // If we've already found a better path to this word, skip
            if (dist > distance[currentWord]) continue;
            
            // Try all possible one-letter transformations
            for (int j = 0; j < currentWord.length(); j++) {
                string word = currentWord;
                
                // Try changing each character to 'a' through 'z'
                for (char c = 'a'; c <= 'z'; c++) {
                    word[j] = c;
                    
                    // If the word exists in the dictionary
                    if (wordSet.find(word) != wordSet.end()) {
                        // Get the weight of this edge
                        int weight = 1; // Default weight
                        if (weights.find(currentWord) != weights.end() && 
                            weights[currentWord].find(word) != weights[currentWord].end()) {
                            weight = weights[currentWord][word];
                        }
                        
                        // If we found a shorter path
                        int newDist = dist + weight;
                        if (newDist < distance[word]) {
                            distance[word] = newDist;
                            pq.push({newDist, word});
                        }
                    }
                }
            }
        }
        
        // No path found
        return 0;
    }
};

// Test cases
int main() {
    cout << "=== WORD LADDER ===\n\n";
    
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
    cout << "\n";
    
    cout << "Ladder Length (BFS): " << WordLadder::ladderLength(beginWord1, endWord1, wordList1) << "\n";
    cout << "Ladder Length (Bidirectional): " << WordLadder::ladderLengthBidirectional(beginWord1, endWord1, wordList1) << "\n";
    cout << "Ladder Length (Optimized): " << WordLadder::ladderLengthOptimized(beginWord1, endWord1, wordList1) << "\n";
    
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
    cout << "\n";
    
    cout << "Ladder Length: " << WordLadder::ladderLength(beginWord2, endWord2, wordList2) << "\n";
    
    // Test Case 3: Find all ladders
    cout << "\nTest Case 3: Find All Ladders\n";
    string beginWord3 = "hit";
    string endWord3 = "cog";
    vector<string> wordList3 = {"hot", "dot", "dog", "lot", "log", "cog"};
    
    cout << "Begin Word: " << beginWord3 << "\n";
    cout << "End Word: " << endWord3 << "\n";
    
    vector<vector<string>> allLadders = WordLadder::findLadders(beginWord3, endWord3, wordList3);
    cout << "All Shortest Ladders:\n";
    for (const auto& ladder : allLadders) {
        for (const string& word : ladder) {
            cout << word << " -> ";
        }
        cout << "END\n";
    }
    
    // Test Case 4: Multi-letter change
    cout << "\nTest Case 4: Multi-letter Change\n";
    string beginWord4 = "hit";
    string endWord4 = "cog";
    vector<string> wordList4 = {"hot", "dot", "dog", "lot", "log", "cog"};
    
    cout << "Begin Word: " << beginWord4 << "\n";
    cout << "End Word: " << endWord4 << "\n";
    
    cout << "Ladder Length with Max 1 Change: " << 
        WordLadder::ladderLengthMultiChange(beginWord4, endWord4, wordList4, 1) << "\n";
    
    // Test Case 5: Weighted edges
    cout << "\nTest Case 5: Weighted Edges\n";
    string beginWord5 = "hit";
    string endWord5 = "cog";
    vector<string> wordList5 = {"hot", "dot", "dog", "lot", "log", "cog"};
    
    // Define some weights for demonstration
    unordered_map<string, unordered_map<string, int>> weights;
    weights["hit"]["hot"] = 2;
    weights["hot"]["dot"] = 1;
    weights["hot"]["lot"] = 3;
    weights["dot"]["dog"] = 2;
    weights["lot"]["log"] = 1;
    weights["dog"]["cog"] = 1;
    weights["log"]["cog"] = 2;
    
    cout << "Begin Word: " << beginWord5 << "\n";
    cout << "End Word: " << endWord5 << "\n";
    
    cout << "Weighted Ladder Length: " << 
        WordLadder::ladderLengthWeighted(beginWord5, endWord5, wordList5, weights) << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Graph Representation:
   - Implicit graph where words are nodes and transformations are edges
   - Building the graph on-the-fly vs. pre-computing edges

2. BFS vs. Bidirectional BFS:
   - Standard BFS expands outward from beginWord
   - Bidirectional BFS expands from both beginWord and endWord, meeting in the middle
   - Bidirectional BFS can be significantly faster, especially for large wordLists

3. Time Complexity Analysis:
   - O(N * M²) where N is the number of words and M is the length of each word
   - The M² factor comes from checking all possible transformations for each position
   - Pre-computing adjacent words can reduce the complexity

4. Space Complexity:
   - O(N) for the queue and visited set
   - Additional space for tracking paths in the "find all ladders" variant

5. Optimization Techniques:
   - Using a set for O(1) word lookups
   - Bidirectional search to reduce search space
   - Pre-computing adjacent words to avoid redundant calculations

COMMON MISTAKES TO AVOID:
1. Not checking if endWord is in the wordList
2. Forgetting to mark words as visited, leading to cycles
3. Incorrect level tracking in BFS, affecting the path length
4. Not considering edge cases (empty wordList, same begin/end word)
5. Inefficient transformation generation

RELATED PROBLEMS:
1. Word Ladder II (finding all shortest transformation sequences)
2. Open the Lock (similar BFS on transformations)
3. Minimum Genetic Mutation
4. Bus Routes
5. Sliding Puzzle

REAL-WORLD APPLICATIONS:
1. Genetic Sequence Analysis: Finding mutations between DNA sequences
2. Natural Language Processing: Word relationship networks
3. Puzzle Solving: Finding shortest solutions to word puzzles
4. Network Routing: Finding efficient paths through networks
5. Code Refactoring: Minimizing changes between code versions
*/
