// LeetCode-1438: https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit
// incomplete

#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
private:
    vector <int> vec;
    int len;
    int limit;
    priority_queue<pair <int, int>, vector<pair <int, int>>> maxHeap;
    priority_queue<pair <int, int>, vector<pair <int, int>>, greater<>> minHeap;

    // ------- init -------

    void init(const vector<int>& nums, int limit) {
        this->limit = limit;
        this->vec = nums;
        this->len = nums.size();
    }

    // ------- helpers -------

    bool isLimitNotBreached() const {
        bool heapsEmpty = minHeap.empty() || maxHeap.empty();
        bool _isLimitNotBreached = !heapsEmpty && ((maxHeap.top().first - minHeap.top().first) <= limit);
        return heapsEmpty || _isLimitNotBreached;
    }

    // ------- heap popping utils -------

    void popMinHeapUntilIndexLessThan(int index) {
        while (!minHeap.empty() && (minHeap.top().second < index)) {
            minHeap.pop();
        }
    }

    void popMaxHeapUntilIndexLessThan(int index) {
        while (!maxHeap.empty() && (maxHeap.top().second < index)) {
            maxHeap.pop();
        }
    }

    // ------- sliding window utils -------

    int expandWindowTillLimitNotBreached(int iHi) {
        while ((iHi < (len - 1)) && isLimitNotBreached()) {
            iHi++;

            int incomingVal = vec[iHi];
            auto mPair = make_pair(incomingVal, iHi);

            minHeap.push(mPair);
            maxHeap.push(mPair);
        }

        return iHi;
    }

    int shrinkWindowTillLimitBreached(int iLo, int iHi) {
        while ((iLo < iHi) && !isLimitNotBreached()) {
            int outgoingVal = vec[iLo];
            iLo++;

            popMinHeapUntilIndexLessThan(iLo);
            popMaxHeapUntilIndexLessThan(iLo);
        }

        return iLo;
    }

public:
    int longestSubarray(const vector<int>& nums, int limit) {
        init(nums, limit);
        if (len <= 1) {
            return 1;
        }

        int longestSubArrLen = 1;

        int iLo = 0;
        int iHi = -1;
        bool windowShifted = true;
        while ((max(iLo, iHi) < len) && windowShifted) {
            windowShifted = false;

            int iHiNew = expandWindowTillLimitNotBreached(iHi);
            if (iHi < iHiNew) {
                int crrSubArrLen = (iHiNew == (len - 1)) ? (iHiNew - iLo + 1) : (iHiNew - iLo);
                longestSubArrLen = max(longestSubArrLen, crrSubArrLen);

                iHi = iHiNew;
                windowShifted = true;
            }

            int iLoNew = shrinkWindowTillLimitBreached(iLo, iHi);
            if (iLo < iLoNew) {
                windowShifted = true;
                iLo = iLoNew;
            }
        }

        return longestSubArrLen;
    }
};
