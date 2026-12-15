class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        // step 1 initialize 
        // indegree and adjency list
        string ans;
        unordered_map<char,unordered_set<char>> adj;
        
        //indegree
        unordered_map<char,int> indegree;

        for(const auto& str : words)
        {
            for (const char ch : str)
            {
                indegree[ch] = 0;
            }
        }


        //step 2 build the edges and check the invalid prefix trap

        for(int i = 0; i+1 <words.size(); i++)
        {
            const string &s1 = words[i];
            const string &s2 = words[i+1];

            int len = min(s1.size(),s2.size());

            bool foundmismatch = false;
            for(int j = 0; j < len ;j++)
            {
                if(s1[j] != s2[j])
                {
                    char u = s1[j];
                    char v = s2[j];

                    // only new edge increment
                    if(adj[u].find(v) == adj[u].end())
                    {
                        adj[u].insert(v);
                        indegree[v]++;
                    }
                    foundmismatch = true;
                    break;
                }
            }

            if(!foundmismatch && s1.size() > s2.size()) return "";
        }


        //step 3 push the candidate whose indegree is 0
        queue<char> q;
        for(const auto& entry : indegree)
        {
            if(entry.second == 0)
            {
                q.push(entry.first);
            }
        }

        // step 4 kahn algorithm BFS loop
        while(!q.empty())
        {
            //fetch the front from the queue
            char ch = q.front();
            q.pop();

            ans += ch;
            // loop every neibhor
            for(char neibhor : adj[ch])
            {
                indegree[neibhor]--;

                if(indegree[neibhor] == 0) 
                {
                    q.push(neibhor);
                }
            }


        }

        if(ans.size() != indegree.size()) return "";

        return ans;
    }
};
