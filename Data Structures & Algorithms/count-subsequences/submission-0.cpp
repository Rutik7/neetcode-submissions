class Solution {
public:
    int helper(string &s ,string &t ,int si, int tj, vector<vector<int>> &dp)
    {
        //base case
        //1. successfully matches all of the t
        if(tj == t.size()) return 1;

        //2. we ran out of the characters s befroe t
        if(si == s.size()) return 0;

        if(dp[si][tj] != -1) return dp[si][tj];

        if(s[si] == t[tj])
        {
            // so here I have 2 options pick and skip
            return dp[si][tj] = helper(s,t,si+1,tj+1,dp) + helper(s,t,si+1,tj,dp);
            
        }
        else
        {
            // only skip option
            return dp[si][tj] = helper(s,t,si+1,tj,dp);
        }
    }
    int numDistinct(string s, string t) {
        int sn = s.size();
        int tn = t.size();

        vector<vector<int>> dp (sn,vector<int>(tn,-1));
        return helper(s,t,0,0,dp);
    }
};