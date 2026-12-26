class Solution {
public:
    int helper(vector<int>& nums, int left,int right,vector<vector<int>>& dp)
    {
        if(left>right)
        {
            // that means only zero balloons remainng
            return 0;
        }
        if(dp[left][right] != -1) return dp[left][right];
        int ans = 0;

        for(int k = left;k<=right;k++)
        {
            // choose k as the last ballon to brust
            // i.e.
            int leftval = (left - 1 < 0) ? 1 : nums[left - 1];
            int rightval = (right+1 >= nums.size() ? 1: nums[right+1]);

            // now I need to call recurssively by 

            // the left subproblem 
            int leftsubproblem = helper(nums,left,k-1,dp);
            int rightsubproblem = helper(nums,k+1,right,dp);

            ans = max(ans,leftval * rightval* nums[k] + leftsubproblem + rightsubproblem);
            
        }

        return dp[left][right] = ans;
    }
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp (n,vector<int> (n,-1));
        return helper(nums,0,n - 1,dp);

    }
};