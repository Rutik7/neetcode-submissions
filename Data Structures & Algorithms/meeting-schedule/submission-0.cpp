/**
 * Definition of Interval:
 * class Interval {
 * public:
 *     int start, end;
 *     Interval(int start, int end) {
 *         this->start = start;
 *         this->end = end;
 *     }
 * }
 */
class Solution {
public:
    bool canAttendMeetings(vector<Interval>& intervals) {
        int n = intervals.size();
        if (n == 0) return true;

        sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b) {
            return a.start < b.start;
        });

        int prevend = intervals[0].end;

        for (int i = 1; i < n; i++) {
            // Overlap (back-to-back meetings like [1,2] and [2,3] are allowed)
            if (prevend > intervals[i].start) {
                return false;
            } else {
                prevend = intervals[i].end;
            }
        }

        return true;
    }
};
