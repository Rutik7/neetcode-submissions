class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // bellman ford algorithm
        // I don't need the adjecency list
        // step 1: initialization of distance array
        vector<int> dist(n,INT_MAX);
        dist[src] = 0;

        // step 2:
        for(int count = 0 ;count< k+1; count++)
        {
            vector<int> temp = dist;
            for(const auto& edge : flights)
            {
                int u = edge[0];
                int v = edge[1];
                int cost = edge[2];

                if(dist[u] != INT_MAX && temp[v] > dist[u] + cost)
                {
                    temp[v] = dist[u] + cost;
                }
            }

            dist = temp;
        }

        // return 
        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};
