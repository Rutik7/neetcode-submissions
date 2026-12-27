class Solution {
public:
    bool helper(string& s,string& p , int i,int j,vector<vector<int>>& dp)
    {
        // both exausted
        if(i >= s.size() && j >= p.size()) return true;
        
        // pattern exausted but still the string s remainng
        if(j >= p.size()) 
            return false;

        if(dp[i][j] != -1) 
            return dp[i][j];

        bool match  = (i < s.size() && (s[i] == p[j] ||
            p[j] == '.'));

        if(j+1 < p.size() && p[j+1] == '*')
        {
            return dp[i][j] = helper(s,p,i,j+2,dp) || (match && helper(s,p,i+1,j,dp));
        }
        else
        {
            return dp[i][j] = match && helper(s,p,i+1,j+1,dp);
        }

    }
    bool isMatch(string s, string p) {
        int n1 = s.size();
        int n2 = p.size();
        vector<vector<int>> dp(n1+1,vector<int>(n2+1,-1));
        return helper(s,p,0,0,dp);
    }
};