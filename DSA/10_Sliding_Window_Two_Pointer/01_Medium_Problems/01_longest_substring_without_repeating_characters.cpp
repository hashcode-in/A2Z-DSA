#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Longest Substring Without Repeating Characters
LeetCode: https://leetcode.com/problems/longest-substring-without-repeating-characters/ (Problem 3)
GeeksforGeeks: https://www.geeksforgeeks.org/length-of-the-longest-substring-without-repeating-characters/

CONCEPT:
Given a string s, find the length of the longest substring without repeating characters.

This is a classic variable-size sliding window problem:
- Expand window by moving right pointer
- Contract window when duplicate found by moving left pointer
- Track maximum window size seen so far

APPROACHES:
1. Brute Force: Check all substrings - O(n³)
2. Sliding Window with Set: Track characters in current window - O(n)
3. Sliding Window with HashMap: Track character positions for optimization - O(n)
4. Optimized HashMap: Jump left pointer directly to avoid redundant moves - O(n)
5. Array-based: Use character array instead of HashMap for ASCII - O(n)
*/

class Solution {
public:
    // APPROACH 1: Brute Force - Check all substrings
    // Time Complexity: O(n³) - n² substrings, each takes O(n) to check uniqueness
    // Space Complexity: O(min(m, n)) - set to store characters, m is charset size
    // Reasoning: Generate all substrings and check each for unique characters
    bool hasUniqueChars(const string& s, int start, int end) {
        unordered_set<char> chars;
        for (int i = start; i <= end; i++) {
            if (chars.count(s[i])) {
                return false;
            }
            chars.insert(s[i]);
        }
        return true;
    }
    
    int lengthOfLongestSubstringBruteForce(string s) {
        int n = s.length();
        int maxLen = 0;
        
        // Check all possible substrings
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (hasUniqueChars(s, i, j)) {
                    maxLen = max(maxLen, j - i + 1);
                }
            }
        }
        
        return maxLen;
    }
    
    // APPROACH 2: Sliding Window with Set
    // Time Complexity: O(2n) = O(n) - each character visited at most twice
    // Space Complexity: O(min(m, n)) - set size, m is charset size
    // Reasoning: Use set to track characters in current window
    int lengthOfLongestSubstringSet(string s) {
        int n = s.length();
        if (n == 0) return 0;
        
        unordered_set<char> window;
        int left = 0, right = 0;
        int maxLen = 0;
        
        while (right < n) {
            // If character not in window, expand window
            if (window.find(s[right]) == window.end()) {
                window.insert(s[right]);
                maxLen = max(maxLen, right - left + 1);
                right++;
            } else {
                // Contract window from left until duplicate is removed
                window.erase(s[left]);
                left++;
            }
        }
        
        return maxLen;
    }
    
    // APPROACH 3: Sliding Window with HashMap
    // Time Complexity: O(n) - each character visited once
    // Space Complexity: O(min(m, n)) - map size, m is charset size
    // Reasoning: Track last seen position of each character
    int lengthOfLongestSubstringHashMap(string s) {
        int n = s.length();
        if (n == 0) return 0;
        
        unordered_map<char, int> charIndex;
        int left = 0;
        int maxLen = 0;
        
        for (int right = 0; right < n; right++) {
            char currentChar = s[right];
            
            // If character seen before and is in current window
            if (charIndex.find(currentChar) != charIndex.end() && 
                charIndex[currentChar] >= left) {
                // Move left pointer to position after the duplicate
                left = charIndex[currentChar] + 1;
            }
            
            // Update character's last seen position
            charIndex[currentChar] = right;
            
            // Update maximum length
            maxLen = max(maxLen, right - left + 1);
        }
        
        return maxLen;
    }
    
    // APPROACH 4: Optimized HashMap (Most Efficient)
    // Time Complexity: O(n) - single pass through string
    // Space Complexity: O(min(m, n)) - map size, m is charset size
    // Reasoning: Jump left pointer directly, avoiding redundant moves
    int lengthOfLongestSubstringOptimized(string s) {
        int n = s.length();
        unordered_map<char, int> lastIndex;
        int maxLen = 0;
        int start = 0;
        
        for (int end = 0; end < n; end++) {
            char currentChar = s[end];
            
            // If character found and is within current window
            if (lastIndex.find(currentChar) != lastIndex.end() && 
                lastIndex[currentChar] >= start) {
                start = lastIndex[currentChar] + 1;
            }
            
            lastIndex[currentChar] = end;
            maxLen = max(maxLen, end - start + 1);
        }
        
        return maxLen;
    }
    
    // APPROACH 5: Array-based (For ASCII characters)
    // Time Complexity: O(n) - single pass
    // Space Complexity: O(1) - fixed size array (128 for ASCII)
    // Reasoning: Use array instead of HashMap for better performance
    int lengthOfLongestSubstringArray(string s) {
        int n = s.length();
        vector<int> lastIndex(128, -1); // ASCII characters
        int maxLen = 0;
        int start = 0;
        
        for (int end = 0; end < n; end++) {
            char currentChar = s[end];
            
            // If character found within current window
            if (lastIndex[currentChar] >= start) {
                start = lastIndex[currentChar] + 1;
            }
            
            lastIndex[currentChar] = end;
            maxLen = max(maxLen, end - start + 1);
        }
        
        return maxLen;
    }
};

// Extended solution with additional functionality
class ExtendedSolution {
public:
    // Return the actual longest substring (not just length)
    string getLongestSubstring(string s) {
        int n = s.length();
        unordered_map<char, int> lastIndex;
        int maxLen = 0;
        int start = 0;
        int bestStart = 0;
        
        for (int end = 0; end < n; end++) {
            char currentChar = s[end];
            
            if (lastIndex.find(currentChar) != lastIndex.end() && 
                lastIndex[currentChar] >= start) {
                start = lastIndex[currentChar] + 1;
            }
            
            lastIndex[currentChar] = end;
            
            if (end - start + 1 > maxLen) {
                maxLen = end - start + 1;
                bestStart = start;
            }
        }
        
        return s.substr(bestStart, maxLen);
    }
    
    // Find all longest substrings (in case of ties)
    vector<string> getAllLongestSubstrings(string s) {
        int n = s.length();
        vector<string> result;
        int maxLen = 0;
        
        // First pass: find maximum length
        unordered_map<char, int> lastIndex;
        int start = 0;
        
        for (int end = 0; end < n; end++) {
            char currentChar = s[end];
            
            if (lastIndex.find(currentChar) != lastIndex.end() && 
                lastIndex[currentChar] >= start) {
                start = lastIndex[currentChar] + 1;
            }
            
            lastIndex[currentChar] = end;
            maxLen = max(maxLen, end - start + 1);
        }
        
        // Second pass: collect all substrings of maximum length
        lastIndex.clear();
        start = 0;
        
        for (int end = 0; end < n; end++) {
            char currentChar = s[end];
            
            if (lastIndex.find(currentChar) != lastIndex.end() && 
                lastIndex[currentChar] >= start) {
                start = lastIndex[currentChar] + 1;
            }
            
            lastIndex[currentChar] = end;
            
            if (end - start + 1 == maxLen) {
                string substring = s.substr(start, maxLen);
                if (find(result.begin(), result.end(), substring) == result.end()) {
                    result.push_back(substring);
                }
            }
        }
        
        return result;
    }
    
    // Count total number of substrings without repeating characters
    int countSubstringsWithoutRepeating(string s) {
        int n = s.length();
        int count = 0;
        
        for (int i = 0; i < n; i++) {
            unordered_set<char> seen;
            for (int j = i; j < n; j++) {
                if (seen.count(s[j])) {
                    break;
                }
                seen.insert(s[j]);
                count++;
            }
        }
        
        return count;
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution sol;
    ExtendedSolution extSol;
    
    cout << "=== LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS ===\n\n";
    
    // Test cases
    vector<string> testCases = {
        "abcabcbb",    // Expected: 3 ("abc")
        "bbbbb",       // Expected: 1 ("b")
        "pwwkew",      // Expected: 3 ("wke")
        "",            // Expected: 0
        "a",           // Expected: 1
        "abcdef",      // Expected: 6 (entire string)
        "aab",         // Expected: 2 ("ab")
        "dvdf",        // Expected: 3 ("vdf")
        "anviaj",      // Expected: 5 ("nviaj")
        "abba"         // Expected: 2 ("ab" or "ba")
    };
    
    for (const string& test : testCases) {
        cout << "Input: \"" << test << "\"\n";
        
        // Test all approaches
        int result1 = sol.lengthOfLongestSubstringSet(test);
        int result2 = sol.lengthOfLongestSubstringHashMap(test);
        int result3 = sol.lengthOfLongestSubstringOptimized(test);
        int result4 = sol.lengthOfLongestSubstringArray(test);
        
        cout << "Set approach: " << result1 << "\n";
        cout << "HashMap approach: " << result2 << "\n";
        cout << "Optimized approach: " << result3 << "\n";
        cout << "Array approach: " << result4 << "\n";
        
        // Get actual substring
        string longestSubstr = extSol.getLongestSubstring(test);
        cout << "Longest substring: \"" << longestSubstr << "\"\n";
        
        // Verify all approaches give same result
        if (result1 == result2 && result2 == result3 && result3 == result4) {
            cout << "✓ All approaches agree\n";
        } else {
            cout << "✗ Approaches disagree!\n";
        }
        
        cout << "---\n";
    }
    
    // Test brute force only on small inputs
    cout << "\n=== BRUTE FORCE TESTING (Small Inputs) ===\n";
    vector<string> smallTests = {"abc", "abcabcbb", "bbbbb"};
    
    for (const string& test : smallTests) {
        int bruteResult = sol.lengthOfLongestSubstringBruteForce(test);
        int optimizedResult = sol.lengthOfLongestSubstringOptimized(test);
        
        cout << "Input: \"" << test << "\" - Brute: " << bruteResult 
             << ", Optimized: " << optimizedResult;
        
        if (bruteResult == optimizedResult) {
            cout << " ✓\n";
        } else {
            cout << " ✗\n";
        }
    }
}

// Performance comparison
void performanceComparison() {
    Solution sol;
    
    cout << "\n=== PERFORMANCE COMPARISON ===\n\n";
    
    // Generate test strings of different sizes
    vector<int> sizes = {100, 1000, 10000};
    
    for (int size : sizes) {
        // Create string with pattern to ensure some duplicates
        string testStr = "";
        for (int i = 0; i < size; i++) {
            testStr += char('a' + (i % 26));
        }
        
        cout << "Testing string of size " << size << ":\n";
        
        // Test different approaches
        auto start = chrono::high_resolution_clock::now();
        int result1 = sol.lengthOfLongestSubstringSet(testStr);
        auto end = chrono::high_resolution_clock::now();
        auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        start = chrono::high_resolution_clock::now();
        int result2 = sol.lengthOfLongestSubstringHashMap(testStr);
        end = chrono::high_resolution_clock::now();
        auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        start = chrono::high_resolution_clock::now();
        int result3 = sol.lengthOfLongestSubstringOptimized(testStr);
        end = chrono::high_resolution_clock::now();
        auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        start = chrono::high_resolution_clock::now();
        int result4 = sol.lengthOfLongestSubstringArray(testStr);
        end = chrono::high_resolution_clock::now();
        auto duration4 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Set: " << result1 << " (" << duration1.count() << " μs)\n";
        cout << "HashMap: " << result2 << " (" << duration2.count() << " μs)\n";
        cout << "Optimized: " << result3 << " (" << duration3.count() << " μs)\n";
        cout << "Array: " << result4 << " (" << duration4.count() << " μs)\n";
        cout << "---\n";
    }
}

// Demonstrate sliding window concept
void demonstrateSlidingWindow() {
    cout << "\n=== SLIDING WINDOW DEMONSTRATION ===\n\n";
    
    string s = "abcabcbb";
    cout << "Demonstrating sliding window on: \"" << s << "\"\n\n";
    
    unordered_map<char, int> lastIndex;
    int start = 0;
    int maxLen = 0;
    string bestSubstring = "";
    
    cout << "Step-by-step execution:\n";
    
    for (int end = 0; end < s.length(); end++) {
        char currentChar = s[end];
        
        cout << "Step " << (end + 1) << ": Processing '" << currentChar << "'\n";
        
        if (lastIndex.find(currentChar) != lastIndex.end() && 
            lastIndex[currentChar] >= start) {
            cout << "  Duplicate found! Moving start from " << start 
                 << " to " << (lastIndex[currentChar] + 1) << "\n";
            start = lastIndex[currentChar] + 1;
        }
        
        lastIndex[currentChar] = end;
        int currentLen = end - start + 1;
        
        cout << "  Current window: [" << start << ", " << end << "] = \"" 
             << s.substr(start, currentLen) << "\" (length: " << currentLen << ")\n";
        
        if (currentLen > maxLen) {
            maxLen = currentLen;
            bestSubstring = s.substr(start, currentLen);
            cout << "  New maximum length: " << maxLen << "\n";
        }
        
        cout << "\n";
    }
    
    cout << "Final result: \"" << bestSubstring << "\" with length " << maxLen << "\n";
}

int main() {
    runTests();
    performanceComparison();
    demonstrateSlidingWindow();
    
    // Interactive testing
    cout << "\n=== INTERACTIVE TESTING ===\n";
    cout << "Enter a string to find longest substring without repeating characters (empty to exit): ";
    
    string input;
    Solution sol;
    ExtendedSolution extSol;
    
    while (getline(cin, input) && !input.empty()) {
        cout << "\nInput: \"" << input << "\"\n";
        
        cout << "\nChoose approach:\n";
        cout << "1. Set-based sliding window\n";
        cout << "2. HashMap-based sliding window\n";
        cout << "3. Optimized HashMap\n";
        cout << "4. Array-based (ASCII only)\n";
        cout << "5. Get actual substring\n";
        cout << "6. Get all longest substrings\n";
        cout << "Enter choice (1-6): ";
        
        int choice;
        cin >> choice;
        cin.ignore(); // Clear newline
        
        switch (choice) {
            case 1: {
                int result = sol.lengthOfLongestSubstringSet(input);
                cout << "Length: " << result << "\n";
                break;
            }
            case 2: {
                int result = sol.lengthOfLongestSubstringHashMap(input);
                cout << "Length: " << result << "\n";
                break;
            }
            case 3: {
                int result = sol.lengthOfLongestSubstringOptimized(input);
                cout << "Length: " << result << "\n";
                break;
            }
            case 4: {
                int result = sol.lengthOfLongestSubstringArray(input);
                cout << "Length: " << result << "\n";
                break;
            }
            case 5: {
                string result = extSol.getLongestSubstring(input);
                cout << "Longest substring: \"" << result << "\"\n";
                break;
            }
            case 6: {
                vector<string> results = extSol.getAllLongestSubstrings(input);
                cout << "All longest substrings:\n";
                for (const string& substr : results) {
                    cout << "  \"" << substr << "\"\n";
                }
                break;
            }
            default:
                cout << "Invalid choice\n";
        }
        
        cout << "\nEnter another string (empty to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. PROBLEM RECOGNITION:
   - "Longest substring" → Variable size sliding window
   - "Without repeating" → Need to track characters in current window
   - Classic sliding window pattern: expand right, contract left when needed

2. SLIDING WINDOW INTUITION:
   - Maintain a window [left, right] with unique characters
   - Expand window by moving right pointer
   - When duplicate found, contract window by moving left pointer
   - Track maximum window size seen

3. OPTIMIZATION EVOLUTION:
   - Brute force: O(n³) - check all substrings
   - Set-based: O(n) - but may move left pointer multiple times
   - HashMap: O(n) - jump left pointer directly to optimal position
   - Array-based: O(n) - faster than HashMap for ASCII characters

4. KEY INSIGHTS:
   - HashMap stores last seen index of each character
   - When duplicate found, jump left pointer to (last_index + 1)
   - Only update left pointer if duplicate is within current window

5. COMMON VARIATIONS:
   - Longest substring with at most k distinct characters
   - Longest substring with at most k repeating characters
   - Shortest substring containing all characters of another string

6. IMPLEMENTATION DETAILS:
   - Handle empty string edge case
   - Ensure left pointer doesn't move backwards
   - Update character index after processing

7. INTERVIEW FOLLOW-UPS:
   - "What if we want the actual substring?" → Track best start position
   - "What if we want all longest substrings?" → Collect during traversal
   - "What about Unicode characters?" → Use HashMap instead of array
   - "Can you optimize space?" → Array for ASCII, but HashMap more general

8. REAL-WORLD APPLICATIONS:
   - Text processing and analysis
   - Data deduplication
   - Pattern matching in streams
   - Cache optimization algorithms
*/
