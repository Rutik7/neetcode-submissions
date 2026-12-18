class Solution {
public:
    // helper
    int helper(vector<int>& coins,int index,int amount,int curramount,vector<vector<int>>& dp)
    {

        if(curramount == amount) return 1;
        if(curramount > amount || index >= coins.size()) return 0;

        if(dp[index][curramount] != -1) return dp[index][curramount];

        int picked = helper(coins,index,amount,curramount+coins[index],dp);
        int skipped = helper(coins,index+1,amount,curramount,dp);

        return dp[index][curramount] = picked + skipped;
    }
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> dp(n,vector<int>(amount+1,-1));

        return helper(coins,0,amount,0,dp);
    }
};