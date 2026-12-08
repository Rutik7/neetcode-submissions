class Solution {
public:
    void  dfs(string start,vector<string> &route, unordered_map<string, priority_queue<string , vector<string> , greater<string>>>& adj)
    {
        // start with jfk
        while(!adj[start].empty())
        {
            string next = adj[start].top();
            adj[start].pop();

            // visit next 
            dfs(next,route,adj);
        }

        route.push_back(start);
    }
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        vector<string> route;

        // step 1 selection of data strucure
        // here our node is string so we need unorederd map
        // {node, [adj list with lexical order]};
        unordered_map< string, priority_queue< string , vector<string> , greater<string> > > adj;

        for(const auto& ticket : tickets)
        {
            adj[ticket[0]].push( ticket[1]);
        }

        // dfs start with jfk
        dfs("JFK", route,adj);
        reverse(route.begin(),route.end());
        return route;
        
    }
};