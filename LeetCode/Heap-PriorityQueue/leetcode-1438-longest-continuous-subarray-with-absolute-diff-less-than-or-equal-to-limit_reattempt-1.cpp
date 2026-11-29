// LeetCode-1438: https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit
// Companies: [Google][Infosys][Amazon][PhonePe][MongoDB][Uber][Capital One][Microsoft][Meta][Visa][Salesforce][Yandex]

// coded after seeing LeetCode editorial

#include <cassert>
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

        // clear both heaps
        while (!maxHeap.empty()) maxHeap.pop();
        while (!minHeap.empty()) minHeap.pop();
    }

    // ------- helpers -------

    bool isLimitNotBreachedDuringWindowExpansion() const {
        bool _isLimitNotBreached = (maxHeap.top().first - minHeap.top().first) <= limit;
        return _isLimitNotBreached;
    }

    bool areHeapsEmpty() const { return minHeap.empty() || maxHeap.empty(); }

    bool isLimitBreachedDuringWindowShrinking() const {
        bool _isLimitBreached = (maxHeap.top().first - minHeap.top().first) > limit;
        return _isLimitBreached;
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
        while ((iHi < len) && (areHeapsEmpty() || isLimitNotBreachedDuringWindowExpansion())) {
            iHi++;
            if (iHi >= len) {
                break;
            }

            int incomingVal = vec[iHi];
            auto mPair = make_pair(incomingVal, iHi);

            minHeap.push(mPair);
            maxHeap.push(mPair);
        }

        return iHi;
    }

    int shrinkWindowTillLimitBreached(int iLo, int iHi) {
        while ((iLo < iHi) && (!areHeapsEmpty() && isLimitBreachedDuringWindowShrinking())) {
            int outgoingVal = vec[iLo];
            iLo++;

            popMinHeapUntilIndexLessThan(iLo);
            popMaxHeapUntilIndexLessThan(iLo);
        }

        return iLo;
    }

public:
    friend class SolutionTest;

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
                iHiNew = min(iHiNew, len);
                int crrSubArrLen = iHiNew - iLo;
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

class SolutionTest {
public:
    void testLongestSubarray() {
        Solution soln = Solution();
        vector <int> numsIn;
        int limitIn;
        int outExpected, outComputed;

        numsIn = {8, 2, 4, 7};
        limitIn = 4;
        outExpected = 2;
        outComputed = soln.longestSubarray(numsIn, limitIn);
        assert(outExpected == outComputed);

        numsIn = {10,1,2,4,7,2};
        limitIn = 5;
        outExpected = 4;
        outComputed = soln.longestSubarray(numsIn, limitIn);
        assert(outExpected == outComputed);

        numsIn = {4,2,2,2,4,4,2,2};
        limitIn = 0;
        outExpected = 3;
        outComputed = soln.longestSubarray(numsIn, limitIn);
        assert(outExpected == outComputed);
    }
};

int main() {
    SolutionTest solnTest = SolutionTest();

    solnTest.testLongestSubarray();

    return 0;
}
