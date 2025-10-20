// Previous approach we were using path array, which can be optimized.
// Keep the visited array.
// vis[node] == 0 --> unvisited,
// vis[node] == 1 --> visited and not on path
// vis[node] == 2 --> visited and on path
/*
Time Complexity:
- Single DFS over all vertices/edges with 3-state visited → O(V + E)

Space Complexity:
- visited array + recursion stack → O(V)
*/