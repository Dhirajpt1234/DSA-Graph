class Solution {
private:
    /*
    Time Complexity:
    - Building edges naively by comparing words: O(N^2 · L), N words, L length
    - BFS traversal: O(N + E); here E ≤ N^2 in naive build
    - Common bound: O(N^2 · L) naive; with patterns can be O(N · L^2)

    Space Complexity:
    - Graph + queue + distances → O(N^2) naive; or O(N · L) with patterns
    */
    void printGraph(unordered_map<string, vector<string>>& adjacencyList) {
        for (auto& node : adjacencyList) {
            cout << node.first << "--> ";
            for (auto& neighbor : node.second) {
                cout << neighbor << " ";
            }
            cout << endl;
        }
    }

    void printDistances(unordered_map<string, int>& distances) {
        cout << endl;
        for (auto& wordDistance : distances) {
            cout << wordDistance.first << " " << wordDistance.second << " ";
        }
        cout << endl;
    }

    int getCharacterDifferenceCount(string firstWord, string secondWord) {
        int wordLength = firstWord.size();
        int differenceCount = 0;

        for (int i = 0; i < wordLength; i++) {
            if (firstWord[i] != secondWord[i]) {
                differenceCount++;
            }
        }

        return differenceCount;
    }

public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_map<string, vector<string>> adjacencyList;

        // Check connections from begin word to word list
        for (int i = 0; i < wordList.size(); i++) {
            if (getCharacterDifferenceCount(beginWord, wordList[i]) == 1) {
                adjacencyList[beginWord].push_back(wordList[i]);
            }
        }

        // Build graph connections between words in word list
        for (int i = 0; i < wordList.size(); i++) {
            for (int j = 0; j < wordList.size(); j++) {
                if (i == j) continue;

                if (getCharacterDifferenceCount(wordList[i], wordList[j]) == 1) {
                    adjacencyList[wordList[i]].push_back(wordList[j]);
                }
            }
        }

        // printGraph(adjacencyList); // Debug print

        // Initialize distance map and queue
        unordered_map<string, int> distances;
        queue<string> bfsQueue;
        
        for (auto& word : wordList) {
            distances[word] = 1e9;
        }

        // Check if end word exists in word list
        if (distances.find(endWord) == distances.end()) {
            return 0;
        }

        distances[beginWord] = 0;
        bfsQueue.push(beginWord);

        // BFS to find shortest path
        while (!bfsQueue.empty()) {
            string currentNode = bfsQueue.front();
            bfsQueue.pop();

            // cout << currentNode << " ----> "; // Debug print

            for (auto& neighbor : adjacencyList[currentNode]) {
                if (distances[currentNode] + 1 < distances[neighbor]) {
                    distances[neighbor] = distances[currentNode] + 1;
                    bfsQueue.push(neighbor);
                }
            }

            // printDistances(distances); // Debug print
        }

        // Return result
        if (distances[endWord] == 1e9) {
            return 0;
        }
        
        return distances[endWord] + 1;
    }
};