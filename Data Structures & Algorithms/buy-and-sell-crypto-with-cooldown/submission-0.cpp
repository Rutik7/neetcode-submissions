class Solution {
public:
    int helper(vector<int>& prices, int index, bool buying, vector<vector<int>>& dp) 
    {
        if (index >= prices.size()) return 0;

        // 1. Check if we already solved this (index, buying) state
        if (dp[index][buying] != -1) return dp[index][buying];

        if (buying) 
        {
            int buy  = -prices[index] + helper(prices, index + 1, false, dp);
            int rest = helper(prices, index + 1, true, dp);
            // 2. Store before returning
            return dp[index][buying] = max(buy, rest);
        } 
        else 
        {
            int sell = prices[index] + helper(prices, index + 2, true, dp);
            int rest = helper(prices, index + 1, false, dp);
            // 2. Store before returning
            return dp[index][buying] = max(sell, rest);
        }
    }

    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        // 3. dp[index][0] = holding (false), dp[index][1] = can buy (true)
        vector<vector<int>> dp(n, vector<int>(2, -1));
        return helper(prices, 0, true, dp);
    }
};