class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        //step 1: initialize the data structure
        // so I need the minheap
        int cost = 0;
        //{ cost,pointindex};
        int n = points.size();
        vector<bool> visited(n,false);

        priority_queue<pair<int,int> , vector<pair<int,int>>, greater<pair<int,int>>> minheap;
        // push index 0 point cost , pointindex 
        minheap.push({0,0});

        while(!minheap.empty())
        {
            // now calculate the distance
            //pop the cheapest candidate
            auto[w,u] = minheap.top();
            minheap.pop();

            if(visited[u]) continue;

            // commit u to the MST 
            // mark the u visited
            visited[u]  = true;
            cost += w;
        
            for(int v = 0;v<n;v++)
            {
                if(!visited[v])
                {
                    int dist = abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]); 

                    minheap.push({dist,v});
                }
            }
        }

        return cost;



    }
};