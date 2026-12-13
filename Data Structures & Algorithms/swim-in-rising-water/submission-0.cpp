class Solution {
public:

    bool canreach(vector<vector<int>>& grid , int mid)
    {
        int n = grid.size();
        vector<vector<bool>> visited (n,vector<bool>(n,false));

        queue<pair<int,int>> q;

        q.push({0,0});
        visited[0][0] = true;

        while(!q.empty())
        {
            auto [r,c] = q.front();
            q.pop();

            if (r == n - 1 && c == n - 1) return true;

            pair<int,int> up    = {r-1,c};
            pair<int,int> down  = {r+1,c};
            pair<int,int> left  = {r,c-1};
            pair<int,int> right = {r,c+1};

            for(auto[nr,nc] : {up,down,left,right})
            {
                if(nr >=0 && nr < n && nc >=0 && nc < n && !visited[nr][nc] && grid[nr][nc] <= mid)
                {
                    visited[nr][nc] = true;
                    q.push({nr,nc});

                }
            }
        }

        return false;

    }

    int swimInWater(vector<vector<int>>& grid) {
        // my plan is to apply Binry search on the algorithms
        int n = grid.size();
        int low = max(grid[0][0],grid[n-1][n-1]);

        int high = (n*n) - 1;

        

        int ans = high;
        while(low <= high)
        {
            int mid = low + (high - low)/2;

            if(canreach(grid,mid))
            {
                ans = mid;
                high = mid-1;
            }
            else
            {
                low = mid+1;
            }
        }

        return ans;
    }
};