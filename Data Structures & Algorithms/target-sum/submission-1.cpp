class Solution {
public:
    
    int helper(vector<int>& nums, int target,int sum,int index,int offset,vector<vector<int>>& dp)
    {
        if(index == nums.size())
        {
            return (sum == target) ? 1: 0;
        }

        if(dp[index][sum + offset] != -1)
        {
            return dp[index][sum+offset];
        }

        // recurssion call
        int add = helper(nums,target,sum+nums[index],index+1,offset,dp);
        int sub = helper(nums,target,sum-nums[index],index+1,offset,dp);

        return dp[index][sum+offset] = add + sub;
    }
    int findTargetSumWays(vector<int>& nums, int target) {

        int n = nums.size();
        int totalsum = 0;
        for(int i : nums) totalsum+=i;

        if(abs(target) > totalsum) return 0;

        vector<vector<int>> dp(n,vector<int>(2*totalsum+1,-1));
        // here to store negative sum need the offset 
        return helper(nums,target,0,0,totalsum,dp);
    }
};