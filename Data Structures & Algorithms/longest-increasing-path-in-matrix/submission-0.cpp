class Solution {
public:
    int helper(vector<vector<int>>& matrix,int r,int c,vector<vector<int>>& dp)
    {
        //base condition
        if(dp[r][c] != 0 ) return dp[r][c];
        // if all direction has less value .. that is dead end return simply 1
        int row = matrix.size();
        int col = matrix[0].size();

        int best = 1;

        //up , down, left right
        vector<pair<int,int>> newdir = {{r-1,c} , {r+1,c} , {r,c-1} , {r,c+1}};

        for(auto& [nr,nc] : newdir)
        {
            if(nr >= 0 && nr < row && nc >= 0 && nc < col && matrix[nr][nc] > matrix[r][c])
            {
                best = max(best,1+helper(matrix,nr,nc,dp));
            }
        }
        //recurssion call
        // check each direction if increasing then call that direction 

        //return statement
        //max of all direction

        return dp[r][c] = best;
    }
    int longestIncreasingPath(vector<vector<int>>& matrix) {
        int ans = 0;
        // add memonization
        int rows = matrix.size();
        int cols = matrix[0].size();

        vector<vector<int>> dp(rows,vector<int>(cols,0));
        for(int i = 0;i<matrix.size();i++)
        {
            for(int j = 0;j<matrix[0].size();j++)
            {
                ans = max(ans,helper(matrix,i,j,dp));
            }
        }
        return ans;
    }
};