class Twitter {
    // userid-> following list
    unordered_map<int,unordered_set<int>> following;

    //userid-> own tweets -> tweetid,timestamp
    unordered_map<int,vector<pair<int,int>>> tweets;

    int timestamp;

    struct customcomparator{
        bool operator() (pair<int,int>& a, pair<int,int>& b)
        {
            return a.second > b.second;
        }
    };
public:
    Twitter() {
        timestamp = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({tweetId,timestamp});
        timestamp++;
    }
    
    vector<int> getNewsFeed(int userId) {
        // I need to show only 10 recent tweets from following and self
        // so I need priority queue minheap

        // pair tweetid - timestamp
        priority_queue< pair<int,int>,
                        vector<pair<int,int>>,
                        customcomparator > minHeap;


        // now feed the minHeap

        // collect all the tweets from following list
        for(auto &followeeId: following[userId])
        {
            for(auto &tweet: tweets[followeeId])
            {
                minHeap.push(tweet);
                if(minHeap.size() > 10) 
                {
                    minHeap.pop();
                }
            }
        }

        // now colloct all the tweets from self

        for(auto& tweet : tweets[userId])
        {
            minHeap.push(tweet);
            if(minHeap.size() > 10) 
            {
                minHeap.pop();
            }
        }

        // now push it into vector

        vector<int> res;

        while(!minHeap.empty())
        {
            res.push_back(minHeap.top().first);
            minHeap.pop();
        }
        reverse(res.begin(),res.end());
        return res;
        

    }
    
    void follow(int followerId, int followeeId) {
        //need to handle self follow
        if(followerId == followeeId) return;

        following[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        //need to handle self unfollow
        if(followerId == followeeId) return;

        following[followerId].erase(followeeId);
    }
};
