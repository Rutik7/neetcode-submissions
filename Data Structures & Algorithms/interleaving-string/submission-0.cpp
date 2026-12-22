class Solution {
public:
    bool helper(string& s1,string& s2, string& s3, int i,int j,vector<vector<int>>& dp)
    {
        // there are two when I reach i at end and j at end
        if(i == s1.size() && j == s2.size()) return true;

        // now check for index k is equel to i or k
        if(dp[i][j] != -1) return dp[i][j];
        bool takefroms1 = false;
        if(i < s1.size() && s1[i] == s3[i+j])
        {
            takefroms1 = helper(s1,s2,s3,i+1,j,dp);
        }

        bool takefroms2 = false;
        if(j < s2.size() && s2[j] == s3[i+j])
        {
            takefroms2 = helper(s1,s2,s3,i,j+1,dp);
        }

        return dp[i][j] = (takefroms1 || takefroms2);

    }
    bool isInterleave(string s1, string s2, string s3) {
        if(s1.size() + s2.size() != s3.size()) return false;

        vector<vector<int>> dp(s1.size()+1, vector<int>(s2.size()+1,-1));
        return helper(s1,s2,s3,0,0,dp);
    }
};