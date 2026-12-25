class Solution {
public:

    int helper(string &w1,string &w2,int i,int j,vector<vector<int>> &dp)
    {
        //base condition
        //1. I ran out of w1 so I need to insert all the remaing characters of w2
        if(i == w1.size()) 
        {
            return w2.size() - j;
        }

        // 2. if I ran out of the w2 so then I have to delete all the remainig characters of w1.
        if(j == w2.size())
        {
            return w1.size() - i;
        }

        if(dp[i][j] != -1) return dp[i][j];

        // actual recurssion
        // if match
        if(w1[i] == w2[j])
        {
            // no operation at that index
            //just move to next index

            return dp[i][j] = helper(w1,w2,i+1,j+1,dp);
        }
        else
        {
            int ist = helper(w1,w2,i,j+1,dp);
            int del = helper(w1,w2,i+1,j,dp);
            int rep = helper(w1,w2,i+1,j+1,dp);
            return dp[i][j] = 1+ min({ist,del,rep});
        }

    }
    int minDistance(string word1, string word2) {
        int w1n = word1.size();
        int w2n = word2.size();
        vector<vector<int>> dp (w1n,vector<int>(w2n,-1));
        return helper(word1,word2,0,0,dp);
    }
};