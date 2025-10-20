//https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1
/*
Time Complexity:
- DFS over all vertices and edges → O(V + E)

Space Complexity:
- vis + path arrays and recursion stack → O(V)
*/

class Solution {
    
    bool dfs(int node , vector<int> &vis, vector<int> &path, vector<int> adj[]){
        vis[node] = 1;
        path[node] = 1;
        
        for(auto it : adj[node]){
            if(vis[it] == 0){
                
                if(dfs(it, vis, path, adj)) return true;
            }else{
                if(path[it] == 1) return true;
            }
        }
        path[node] = 0;
        return false;
    }
    
  public:
    bool isCyclic(int V, vector<vector<int>> &edges) {
        //prepare graph. 
        vector<int> adj[V];
        for(auto &it : edges){
            adj[it[0]].push_back(it[1]);
        }
        
        
        // preprea utils.
        vector<int> vis(V,0);
        vector<int> path(V,0);
        
        for(int i = 0 ; i < V ; i++){
            if(vis[i] == 0 ){
                if(dfs(i, vis, path, adj)) return true;
            }
        }
        
        return false;
        
    }
};