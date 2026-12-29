class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(),intervals.end());
        int n = intervals.size();
        int prevend = intervals[0][1];
        int count = 0;
        for(int i = 1;i<n;i++)
        {
            //if overlapped
            if(prevend > intervals[i][0])
            {
                count++;
                prevend = min(prevend,intervals[i][1]);
            }
            else
            {
                prevend = intervals[i][1];
            }
        }

        return count;
    }
};