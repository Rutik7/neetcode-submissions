class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // step 1 make a adjecency list
        // each entry stores {neibhor_node , edge_weight}
        vector<vector<pair<int,int>>> adj(n+1);

        for(const auto& edge: times)
        {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];

            adj[u].push_back({v,w}); // we only given the directed graph u->v with cost w
        }

        // step 2: the dist array and the Min_heap
        vector<int> dist (n+1,INT_MAX);
        dist[k] = 0;

        priority_queue< pair<int,int>,
                        vector<pair<int,int>>,
                        greater<pair<int,int>>
                        > pq;
        // storing {current distance , node} push currenct distance first so c++ pair compairs by distance
        pq.push({0,k});

        while(!pq.empty())
        {
            auto [d , u] = pq.top();
            pq.pop();

            // a shorter path to u was already processed
            if(d > dist[u]) continue;

            // edge releaxation
            for(const auto& [v,w] : adj[u])
            {
                if(dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w; //dist stops beings INT_max right here
                    pq.push({dist[v],v});
                }
            }
        }

        // step 4 : endgame 
        int min_time = 0;
        for(int i = 1;i<dist.size();i++)
        {
            if(dist[i] == INT_MAX) return -1;
            min_time = max(min_time, dist[i]);
        }

        return min_time;
    }
};