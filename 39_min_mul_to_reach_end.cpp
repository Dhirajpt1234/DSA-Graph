// User function Template for C++
// #define mod 100000

class Solution {
    public:
      /*
      Time Complexity:
      - State space size ≈ M (modulus). Each state explores F multipliers → O(M · F)
      - Using min-heap but edges unweighted (each step +1), can be viewed as BFS

      Space Complexity:
      - Distance array over modulo space + heap/queue → O(M)
      */
      int minimumMultiplications(vector<int>& arr, int start, int end) {
          // code here
          if (start == end) return 0;
          int n = arr.size();
          
          const int mod = 100000;
          
          vector<int> dist(mod + 10, 1e8);
          
          priority_queue<
          pair<int, int>,
          vector<pair<int, int>>,
          greater<pair<int, int>>
          > pq;
          
          dist[start] = 0;
          pq.push({0, start});
          
          
          while (!pq.empty()) {
              int node = pq.top().second;
              int wt = pq.top().first;
              
              pq.pop();
              
              for (int i = 0; i < n; i++) {
                  int nextNode = node * arr[i];
                  nextNode = nextNode % mod;
                  int nextWt = wt + 1;
                  
                  if (nextNode == end) return nextWt;
                  
                  if (dist[nextNode] > nextWt) {
                      dist[nextNode] = nextWt;
                      pq.push({nextWt, nextNode});
                  }
              }
          }
          
          if (dist[end] == 1e8) return -1;
  
      }
  };
  