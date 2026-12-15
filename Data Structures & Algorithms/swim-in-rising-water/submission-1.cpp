class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        //visited array
        vector<vector<bool>> visited(n,vector<bool>(n,false));
        // min -heap

        using T = pair<int,pair<int,int>>;
        priority_queue<T,vector<T> ,greater<T>> minheap;
        // {time, row,col};
        minheap.push({grid[0][0], {0,0}});
        

        //now BFS 
        while(!minheap.empty())
        {
            //fetch the top
            auto[time,pos] = minheap.top();
            auto[r,c] = pos;
            minheap.pop();

            // skip the mark and visited
            if(visited[r][c]) continue;

            visited[r][c] = true;

            // check the goal
            if(r==n-1 && c==n-1)
            {
                return time;
            }

            // now BFS
            pair<int,int> up    = {r-1,c};
            pair<int,int> down  = {r+1,c};
            pair<int,int> left  = {r,c-1};
            pair<int,int> right = {r,c+1};

            for(auto[nr,nc] : {up,down,left,right})
            {
                if(nr >= 0 && nr<n && nc>=0 && nc < n && !visited[nr][nc])
                {
                    int newtime = max(time,grid[nr][nc]);
                    minheap.push({newtime,{nr,nc}});
                }
            }



        }

        return -1; // safe fallback
    }
};

