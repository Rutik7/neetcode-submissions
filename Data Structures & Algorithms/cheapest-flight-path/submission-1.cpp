class Solution {
   public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // step 1 need the adjency list
        //{src : {destination1, price} , {destination2,price} }
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& route : flights) {
            adj[route[0]].push_back({route[1], route[2]});
        }

        // min-heap
        // what will it stores
        // {cost , {airport, stops}}
        using T = pair<int, pair<int, int>>;
        priority_queue<T, vector<T>, greater<T>> minheap;
        vector<int> best_stops(n,INT_MAX);
        minheap.push({0, {src, 0}});

        // step 2 BFS
        while (!minheap.empty()) {
            // fetch from the minheap
            const auto curr = minheap.top();
            minheap.pop();

            int cost = curr.first;
            int airport = curr.second.first;
            int stops = curr.second.second;

            if(stops >= best_stops[airport]) continue;
            best_stops[airport] = stops;
            // check did I reach the destination?
            if (airport == dst) {
                if (stops <= k+1) {
                    return cost;
                }
            }

            // now explore the neibhour

            for (const auto& neibhour : adj[airport]) {
                // push into minheap
                int nextcost = cost + neibhour.second;
                int nextairport = neibhour.first;
                minheap.push({nextcost,{nextairport,stops+1}});
            }
        }

        return -1;
    }
};
