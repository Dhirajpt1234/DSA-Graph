class Solution {
private:
    /*
    Time Complexity:
    - Building precedence edges by comparing adjacent words: O(S) where S is total characters
    - Topological sort (Kahn) over K chars and E edges: O(K + E)
    - Overall: O(S + K + E)

    Space Complexity:
    - Graph + indegree maps and queues: O(K + E)
    */
    void print(vector<int>& arr) {
        for (auto it : arr) {
            cout << it << " ";
        }
        cout << endl;
    }
    
    void print(unordered_map<char, vector<char>>& graph) {
        for (auto& ch : graph) {
            cout << ch.first << "--> ";
            for (auto it : ch.second) {
                cout << it << " ";
            }
            cout << endl;
        }
    }
    
    unordered_set<char> getUniquesChars(vector<string>& words) {
        unordered_set<char> st;
        
        for (int i = 0; i < words.size(); i++) {
            for (auto ch : words[i]) {
                st.insert(ch);
            }
        }
        
        return st;
    }

public:
    string findOrder(vector<string>& words) {
        // Get all unique characters from the words
        unordered_set<char> chars = getUniquesChars(words);
        int n = chars.size();
        
        // Create graph using adjacency list
        unordered_map<char, vector<char>> graph;
        
        // Build graph by comparing adjacent words
        for (int i = 0; i < words.size() - 1; i++) {
            string s1 = words[i];
            string s2 = words[i + 1];
            
            int j = 0;
            
            // Find first differing character
            while (j < s1.size() && j < s2.size() && s1[j] == s2[j]) {
                j++;
            }
            
            // Add edge if both strings have characters at position j
            if (j < s1.size() && j < s2.size()) {
                graph[s1[j]].push_back(s2[j]);
            }
        }
        
        // print(graph); // Debug print
        
        // Calculate indegree for each character
        unordered_map<char, int> indegree;
        for (auto it : chars) {
            indegree[it] = 0;
        }
        
        for (auto nodes : graph) {
            for (auto it : nodes.second) {
                indegree[it]++;
            }
        }
        
        // Kahn's algorithm for topological sort
        queue<char> q;
        for (auto it : indegree) {
            if (it.second == 0) {
                q.push(it.first);
            }
        }
        
        string ans = "";
        
        while (!q.empty()) {
            char node = q.front();
            q.pop();
            
            ans.push_back(node);
            
            // Process neighbors
            for (auto it : graph[node]) {
                indegree[it]--;
                
                if (indegree[it] == 0) {
                    q.push(it);
                }
            }
        }
        
        // Check if all characters were processed (no cycle)
        if (ans.size() != chars.size()) {
            return "";
        }
        
        return ans;
    }
};