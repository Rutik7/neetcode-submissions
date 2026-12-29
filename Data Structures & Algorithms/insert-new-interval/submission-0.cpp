class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> result;

        int n = intervals.size();
        bool inserted = false;
        for(int i = 0;i<n;i++)
        {
            int s = intervals[i][0];
            int e = intervals[i][1];

            if(e < newInterval[0])
            {
                // current interval finishes strictely before new interval starts 
                // push the current interval directly
                result.push_back(intervals[i]);
            }
            else if(s > newInterval[1])
            {
                // 1st new interval
                // current interval starts strictly after newInterval ends -> no overlap
                if(!inserted)
                {
                    result.push_back(newInterval);
                    inserted = true;
                }
                result.push_back(intervals[i]);
            }
            else
            {
                // overlapped! current interval touches or crosses newInterval
                // expand newInterval's start(min) and end (max)
                // do not push yet
                if(!inserted)
                {
                    newInterval[0] = min(s,newInterval[0]);
                    newInterval[1] = max(e,newInterval[1]);
                }
            }
        }

        if(!inserted) result.push_back(newInterval);

        return result;
    }
};