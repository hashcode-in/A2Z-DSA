/*
PROBLEM: Accounts Merge
DIFFICULTY: Medium
COMPANIES: Facebook, Amazon, Google, Microsoft
LEETCODE: https://leetcode.com/problems/accounts-merge/

PROBLEM STATEMENT:
Given a list of accounts where each element accounts[i] is a list of strings, where the first element accounts[i][0] is a name, and the rest of the elements are emails representing emails of the account.

Now, we would like to merge these accounts. Two accounts definitely belong to the same person if there is some common email to both accounts. Note that even if two accounts have the same name, they may belong to different people as people could have the same name. A person can have any number of accounts initially, but all of their accounts definitely have the same name.

After merging the accounts, return the accounts in the following format: the first element of each account is the name, and the rest of the elements are emails in sorted order. The accounts themselves can be returned in any order.

Example 1:
Input: accounts = [["John","johnsmith@mail.com","john_newyork@mail.com"],["John","johnsmith@mail.com","john00@mail.com"],["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
Output: [["John","john00@mail.com","john_newyork@mail.com","johnsmith@mail.com"],["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
Explanation:
The first and second John's are the same person as they share the email "johnsmith@mail.com".
The third John and Mary are different people as none of their email addresses are used by other accounts.
We could return these accounts in any order, for example the answer [['Mary', 'mary@mail.com'], ['John', 'johnnybravo@mail.com'], ['John', 'john00@mail.com', 'john_newyork@mail.com', 'johnsmith@mail.com']] would still be accepted.

Example 2:
Input: accounts = [["Gabe","Gabe0@m.co","Gabe3@m.co","Gabe1@m.co"],["Kevin","Kevin3@m.co","Kevin5@m.co","Kevin0@m.co"],["Ethan","Ethan5@m.co","Ethan4@m.co","Ethan0@m.co"],["Hanzo","Hanzo3@m.co","Hanzo1@m.co","Hanzo0@m.co"],["Fern","Fern5@m.co","Fern1@m.co","Fern0@m.co"]]
Output: [["Ethan","Ethan0@m.co","Ethan4@m.co","Ethan5@m.co"],["Gabe","Gabe0@m.co","Gabe1@m.co","Gabe3@m.co"],["Hanzo","Hanzo0@m.co","Hanzo1@m.co","Hanzo3@m.co"],["Kevin","Kevin0@m.co","Kevin3@m.co","Kevin5@m.co"],["Fern","Fern0@m.co","Fern1@m.co","Fern5@m.co"]]

APPROACH & INTUITION:
This problem can be solved using the Disjoint Set (Union-Find) data structure:

1. Each email address is a node in our graph.
2. Two email addresses are connected if they appear in the same account.
3. We need to find all connected components of email addresses.
4. For each connected component, we need to find the owner (name) and list all emails in sorted order.

The algorithm steps are:
1. Initialize a Disjoint Set data structure.
2. Assign each email address to its own set.
3. For each account, union all email addresses together.
4. After processing all accounts, group emails by their representative (root).
5. For each group, find the owner (name) and sort the emails.
6. Return the result in the required format.

We also need to maintain a mapping from email to name to determine the owner of each connected component.

TIME COMPLEXITY:
- Time Complexity: O(N * K * log(N * K)), where N is the number of accounts and K is the maximum number of emails in an account. The log factor comes from the Union-Find operations and sorting the emails.
- Space Complexity: O(N * K) for storing the email-to-index mapping, disjoint set, and the result.

SDE II INTERVIEW FOCUS:
- Understanding how to model the problem as a graph problem
- Effectively using the Disjoint Set data structure
- Handling string operations and data transformations
- Dealing with multiple data structures together (maps, sets, vectors)
*/

#include <bits/stdc++.h>
using namespace std;

class AccountsMerge {
private:
    // Disjoint Set (Union-Find) data structure
    class DisjointSet {
    private:
        unordered_map<string, string> parent;
        unordered_map<string, int> rank;
        
    public:
        // Initialize a new set with element x as its own parent
        void makeSet(const string& x) {
            if (parent.find(x) == parent.end()) {
                parent[x] = x;
                rank[x] = 0;
            }
        }
        
        // Find the representative (or root) of the set that includes x
        string find(const string& x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]); // Path compression
            }
            return parent[x];
        }
        
        // Union by rank: Attach smaller rank tree under root of higher rank tree
        void unionSets(const string& x, const string& y) {
            string rootX = find(x);
            string rootY = find(y);
            
            if (rootX == rootY) {
                return; // Already in the same set
            }
            
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    };
    
public:
    // APPROACH 1: Using Disjoint Set
    static vector<vector<string>> mergeAccounts(vector<vector<string>>& accounts) {
        DisjointSet ds;
        
        // Step 1: Create email to name mapping and initialize disjoint set
        unordered_map<string, string> emailToName;
        
        for (const auto& account : accounts) {
            string name = account[0];
            
            // Skip accounts with no emails
            if (account.size() <= 1) {
                continue;
            }
            
            // Process all emails in the account
            for (int i = 1; i < account.size(); i++) {
                string email = account[i];
                
                // Map email to name
                emailToName[email] = name;
                
                // Initialize disjoint set for the email
                ds.makeSet(email);
            }
        }
        
        // Step 2: Union emails within the same account
        for (const auto& account : accounts) {
            // Skip accounts with no emails
            if (account.size() <= 1) {
                continue;
            }
            
            // Union all emails in the account with the first email
            string firstEmail = account[1];
            
            for (int i = 2; i < account.size(); i++) {
                ds.unionSets(firstEmail, account[i]);
            }
        }
        
        // Step 3: Group emails by their representative (root)
        unordered_map<string, vector<string>> components;
        
        for (const auto& [email, _] : emailToName) {
            string root = ds.find(email);
            components[root].push_back(email);
        }
        
        // Step 4: Form the result
        vector<vector<string>> result;
        
        for (auto& [root, emails] : components) {
            // Sort the emails
            sort(emails.begin(), emails.end());
            
            // Create a new account with name and emails
            vector<string> account;
            account.push_back(emailToName[root]); // Add the name
            
            // Add all sorted emails
            for (const string& email : emails) {
                account.push_back(email);
            }
            
            result.push_back(account);
        }
        
        return result;
    }
    
    // APPROACH 2: Using Graph DFS
    static vector<vector<string>> mergeAccountsDFS(vector<vector<string>>& accounts) {
        // Step 1: Build the graph and email to name mapping
        unordered_map<string, vector<string>> graph;
        unordered_map<string, string> emailToName;
        
        // Connect emails within the same account
        for (const auto& account : accounts) {
            string name = account[0];
            
            // Skip accounts with no emails
            if (account.size() <= 1) {
                continue;
            }
            
            // Process all emails in the account
            for (int i = 1; i < account.size(); i++) {
                string email = account[i];
                
                // Map email to name
                emailToName[email] = name;
                
                // Connect the first email with all other emails in the account
                if (i > 1) {
                    graph[account[1]].push_back(email);
                    graph[email].push_back(account[1]);
                }
            }
        }
        
        // Step 2: Perform DFS to find connected components
        unordered_set<string> visited;
        vector<vector<string>> result;
        
        for (const auto& [email, _] : emailToName) {
            if (visited.find(email) == visited.end()) {
                // Found a new connected component
                vector<string> component;
                dfs(graph, email, visited, component);
                
                // Sort the emails
                sort(component.begin(), component.end());
                
                // Create a new account with name and emails
                vector<string> account;
                account.push_back(emailToName[email]); // Add the name
                
                // Add all sorted emails
                for (const string& e : component) {
                    account.push_back(e);
                }
                
                result.push_back(account);
            }
        }
        
        return result;
    }
    
    // Helper function for DFS approach
    static void dfs(const unordered_map<string, vector<string>>& graph, const string& email, 
                   unordered_set<string>& visited, vector<string>& component) {
        visited.insert(email);
        component.push_back(email);
        
        // If the email is not in the graph, it means it's a singleton account
        if (graph.find(email) == graph.end()) {
            return;
        }
        
        for (const string& neighbor : graph.at(email)) {
            if (visited.find(neighbor) == visited.end()) {
                dfs(graph, neighbor, visited, component);
            }
        }
    }
    
    // VARIATION 1: Find the total number of unique people after merging
    static int countUniquePeople(vector<vector<string>>& accounts) {
        DisjointSet ds;
        
        // Map to track which account indices belong to which person
        unordered_map<int, string> accountToName;
        unordered_map<string, int> emailToAccount;
        
        // Initialize disjoint set and mappings
        for (int i = 0; i < accounts.size(); i++) {
            string name = accounts[i][0];
            accountToName[i] = name;
            
            // Process all emails in the account
            for (int j = 1; j < accounts[i].size(); j++) {
                string email = accounts[i][j];
                
                // If this email is already seen, union the accounts
                if (emailToAccount.find(email) != emailToAccount.end()) {
                    int existingAccount = emailToAccount[email];
                    ds.unionSets(to_string(existingAccount), to_string(i));
                } else {
                    emailToAccount[email] = i;
                }
                
                // Initialize disjoint set for the account
                ds.makeSet(to_string(i));
            }
        }
        
        // Count unique components (people)
        unordered_set<string> uniquePeople;
        
        for (int i = 0; i < accounts.size(); i++) {
            string root = ds.find(to_string(i));
            uniquePeople.insert(root);
        }
        
        return uniquePeople.size();
    }
    
    // VARIATION 2: Find accounts with the maximum number of emails
    static vector<string> findAccountWithMostEmails(vector<vector<string>>& accounts) {
        DisjointSet ds;
        
        // Step 1: Create email to name mapping and initialize disjoint set
        unordered_map<string, string> emailToName;
        
        for (const auto& account : accounts) {
            string name = account[0];
            
            // Skip accounts with no emails
            if (account.size() <= 1) {
                continue;
            }
            
            // Process all emails in the account
            for (int i = 1; i < account.size(); i++) {
                string email = account[i];
                
                // Map email to name
                emailToName[email] = name;
                
                // Initialize disjoint set for the email
                ds.makeSet(email);
            }
        }
        
        // Step 2: Union emails within the same account
        for (const auto& account : accounts) {
            // Skip accounts with no emails
            if (account.size() <= 1) {
                continue;
            }
            
            // Union all emails in the account with the first email
            string firstEmail = account[1];
            
            for (int i = 2; i < account.size(); i++) {
                ds.unionSets(firstEmail, account[i]);
            }
        }
        
        // Step 3: Group emails by their representative (root)
        unordered_map<string, vector<string>> components;
        
        for (const auto& [email, _] : emailToName) {
            string root = ds.find(email);
            components[root].push_back(email);
        }
        
        // Step 4: Find the account with the most emails
        string maxRoot = "";
        int maxEmails = 0;
        
        for (const auto& [root, emails] : components) {
            if (emails.size() > maxEmails) {
                maxEmails = emails.size();
                maxRoot = root;
            }
        }
        
        // Create the result account
        vector<string> result;
        
        if (!maxRoot.empty()) {
            result.push_back(emailToName[maxRoot]); // Add the name
            
            // Add all emails (sorted)
            vector<string> emails = components[maxRoot];
            sort(emails.begin(), emails.end());
            
            for (const string& email : emails) {
                result.push_back(email);
            }
        }
        
        return result;
    }
    
    // VARIATION 3: Find if two users share any common email
    static bool shareCommonEmail(vector<vector<string>>& accounts, int user1, int user2) {
        // Validate indices
        if (user1 < 0 || user1 >= accounts.size() || user2 < 0 || user2 >= accounts.size()) {
            return false;
        }
        
        // Extract emails for both users
        unordered_set<string> emails1, emails2;
        
        for (int i = 1; i < accounts[user1].size(); i++) {
            emails1.insert(accounts[user1][i]);
        }
        
        for (int i = 1; i < accounts[user2].size(); i++) {
            emails2.insert(accounts[user2][i]);
        }
        
        // Check for common emails
        for (const string& email : emails1) {
            if (emails2.find(email) != emails2.end()) {
                return true;
            }
        }
        
        return false;
    }
};

// Test cases
int main() {
    cout << "=== ACCOUNTS MERGE ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<string>> accounts1 = {
        {"John", "johnsmith@mail.com", "john_newyork@mail.com"},
        {"John", "johnsmith@mail.com", "john00@mail.com"},
        {"Mary", "mary@mail.com"},
        {"John", "johnnybravo@mail.com"}
    };
    
    cout << "Input accounts:\n";
    for (const auto& account : accounts1) {
        cout << account[0] << ": ";
        for (int i = 1; i < account.size(); i++) {
            cout << account[i] << " ";
        }
        cout << endl;
    }
    
    vector<vector<string>> result1_unionFind = AccountsMerge::mergeAccounts(accounts1);
    
    cout << "\nMerged accounts (Union-Find):\n";
    for (const auto& account : result1_unionFind) {
        cout << account[0] << ": ";
        for (int i = 1; i < account.size(); i++) {
            cout << account[i] << " ";
        }
        cout << endl;
    }
    
    vector<vector<string>> result1_dfs = AccountsMerge::mergeAccountsDFS(accounts1);
    
    cout << "\nMerged accounts (DFS):\n";
    for (const auto& account : result1_dfs) {
        cout << account[0] << ": ";
        for (int i = 1; i < account.size(); i++) {
            cout << account[i] << " ";
        }
        cout << endl;
    }
    
    // Test Case 2: Another example
    cout << "\nTest Case 2: Another example\n";
    vector<vector<string>> accounts2 = {
        {"Gabe", "Gabe0@m.co", "Gabe3@m.co", "Gabe1@m.co"},
        {"Kevin", "Kevin3@m.co", "Kevin5@m.co", "Kevin0@m.co"},
        {"Ethan", "Ethan5@m.co", "Ethan4@m.co", "Ethan0@m.co"},
        {"Hanzo", "Hanzo3@m.co", "Hanzo1@m.co", "Hanzo0@m.co"},
        {"Fern", "Fern5@m.co", "Fern1@m.co", "Fern0@m.co"}
    };
    
    cout << "Input accounts:\n";
    for (const auto& account : accounts2) {
        cout << account[0] << ": ";
        for (int i = 1; i < account.size(); i++) {
            cout << account[i] << " ";
        }
        cout << endl;
    }
    
    vector<vector<string>> result2 = AccountsMerge::mergeAccounts(accounts2);
    
    cout << "\nMerged accounts:\n";
    for (const auto& account : result2) {
        cout << account[0] << ": ";
        for (int i = 1; i < account.size(); i++) {
            cout << account[i] << " ";
        }
        cout << endl;
    }
    
    // Test Case 3: Count unique people
    cout << "\nTest Case 3: Count unique people\n";
    vector<vector<string>> accounts3 = {
        {"John", "johnsmith@mail.com", "john_newyork@mail.com"},
        {"John", "johnsmith@mail.com", "john00@mail.com"},
        {"Mary", "mary@mail.com"},
        {"John", "johnnybravo@mail.com"}
    };
    
    int uniquePeople3 = AccountsMerge::countUniquePeople(accounts3);
    cout << "Number of unique people: " << uniquePeople3 << endl;
    
    // Test Case 4: Find account with most emails
    cout << "\nTest Case 4: Find account with most emails\n";
    vector<vector<string>> accounts4 = {
        {"John", "johnsmith@mail.com", "john_newyork@mail.com"},
        {"John", "johnsmith@mail.com", "john00@mail.com", "john_chicago@mail.com", "john_boston@mail.com"},
        {"Mary", "mary@mail.com"},
        {"John", "johnnybravo@mail.com"}
    };
    
    vector<string> mostEmails4 = AccountsMerge::findAccountWithMostEmails(accounts4);
    
    cout << "Account with most emails:\n";
    if (!mostEmails4.empty()) {
        cout << mostEmails4[0] << ": ";
        for (int i = 1; i < mostEmails4.size(); i++) {
            cout << mostEmails4[i] << " ";
        }
        cout << endl;
    } else {
        cout << "No accounts found!" << endl;
    }
    
    // Test Case 5: Check if two users share a common email
    cout << "\nTest Case 5: Check if two users share a common email\n";
    vector<vector<string>> accounts5 = {
        {"John", "johnsmith@mail.com", "john_newyork@mail.com"},
        {"John", "johnsmith@mail.com", "john00@mail.com"},
        {"Mary", "mary@mail.com"},
        {"John", "johnnybravo@mail.com"}
    };
    
    bool shareEmail5_1 = AccountsMerge::shareCommonEmail(accounts5, 0, 1);
    bool shareEmail5_2 = AccountsMerge::shareCommonEmail(accounts5, 0, 2);
    
    cout << "Do users 0 and 1 share a common email? " << (shareEmail5_1 ? "Yes" : "No") << endl;
    cout << "Do users 0 and 2 share a common email? " << (shareEmail5_2 ? "Yes" : "No") << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Modeling:
   - Understanding how to model the problem as a graph problem
   - Recognizing that emails are nodes and accounts are edges
   - Applying connected components to group related accounts

2. Algorithm Selection:
   - Union-Find vs DFS for finding connected components
   - Time and space complexity differences
   - Trade-offs between approaches

3. Implementation Details:
   - Efficient handling of strings and string comparisons
   - Managing the disjoint set data structure
   - Properly sorting and organizing the results

4. Edge Cases:
   - Accounts with no emails
   - Accounts with the same name but different emails
   - Accounts with the same email but different names (which is not allowed by the problem statement)
   - Empty input or accounts with duplicate emails

5. Extensions:
   - Finding unique people after merging
   - Identifying accounts with the most emails
   - Determining if two users share a common email

COMMON MISTAKES TO AVOID:
1. Not properly initializing the disjoint set for all emails
2. Incorrectly handling the mapping between emails and names
3. Not sorting the emails in the final result
4. Inefficient string operations or unnecessary copying
5. Failing to handle edge cases like accounts with no emails

RELATED PROBLEMS:
1. Number of Connected Components in an Undirected Graph
2. Most Stones Removed with Same Row or Column
3. Redundant Connection
4. Number of Provinces
5. Similar String Groups
*/
