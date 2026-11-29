// LeetCode-1438: https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit
// Companies: [Google][Infosys][Amazon][PhonePe][MongoDB][Uber][Capital One][Microsoft][Meta][Visa][Salesforce][Yandex]

// coded after seeing LeetCode editorial
// very similar to attempt-1 in terms of impl

// this deque variants is the fastest of all; understandably so: because here sorted order is not maintained by
// any logarithmic no of comparisons; rather by popping out elements based on monotonicity condition; much like
// monotonic stack (and hence it runs in linear time too)

#include <cassert>
#include <vector>
#include <deque>
#include <utility>

using namespace std;

class Solution {
private:
    vector <int> vec;
    int len;
    int limit;
    deque<pair <int, int>> maxDeque;
    deque<pair <int, int>> minDeque;

    // ------- init -------

    void init(const vector<int>& nums, int limit) {
        this->limit = limit;
        this->vec = nums;
        this->len = nums.size();

        // clear both deques
        minDeque.clear();
        maxDeque.clear();
    }

    // ------- helpers -------

    bool isLimitNotBreachedDuringWindowExpansion() const {
        bool _isLimitNotBreached = (maxDeque.front().first - minDeque.front().first) <= limit;
        return _isLimitNotBreached;
    }

    bool areDequesEmpty() const { return minDeque.empty() || maxDeque.empty(); }

    bool isLimitBreachedDuringWindowShrinking() const {
        bool _isLimitBreached = (maxDeque.front().first - minDeque.front().first) > limit;
        return _isLimitBreached;
    }

    // ------- deque insertion utils -------

    void insertIntoMinDeque(int idx) {
        int val = vec[idx];
        pair <int, int> valIdxPair = {val, idx};

        if (minDeque.empty() || (val <= minDeque.front().first)) {
            minDeque.clear();
            minDeque.push_front(valIdxPair);
            return;
        }

        popMinDequeUntilValGreaterThan(val);

        minDeque.push_back(valIdxPair);
    }

    void insertIntoMaxDeque(int idx) {
        int val = vec[idx];
        pair <int, int> valIdxPair = {val, idx};

        if (maxDeque.empty() || (val >= maxDeque.front().first)) {
            maxDeque.clear();
            maxDeque.push_front(valIdxPair);
            return;
        }

        popMaxDequeUntilValLessThan(val);

        maxDeque.push_back(valIdxPair);
    }

    // ------- deque popping utils -------

    void popMinDequeUntilValGreaterThan(int val) {
        while (!minDeque.empty() && (minDeque.back().first >= val)) {
            minDeque.pop_back();
        }
    }

    void popMaxDequeUntilValLessThan(int val) {
        while (!maxDeque.empty() && (maxDeque.back().first < val)) {
            maxDeque.pop_back();
        }
    }

    void popMinDequeUntilIndexLessThan(int idx) {
        while (!minDeque.empty() && (minDeque.front().second < idx)) {
            minDeque.pop_front();
        }
    }

    void popMaxDequeUntilIndexLessThan(int idx) {
        while (!maxDeque.empty() && (maxDeque.front().second < idx)) {
            maxDeque.pop_front();
        }
    }

    // ------- sliding window utils -------

    int expandWindowTillLimitNotBreached(int iHi) {
        while ((iHi < len) && (areDequesEmpty() || isLimitNotBreachedDuringWindowExpansion())) {
            iHi++;
            if (iHi >= len) {
                break;
            }

            int incomingVal = vec[iHi];

            insertIntoMinDeque(iHi);
            insertIntoMaxDeque(iHi);
        }

        return iHi;
    }

    int shrinkWindowTillLimitBreached(int iLo, int iHi) {
        while ((iLo < iHi) && (!areDequesEmpty() && isLimitBreachedDuringWindowShrinking())) {
            int outgoingVal = vec[iLo];
            iLo++;

            popMinDequeUntilIndexLessThan(iLo);
            popMaxDequeUntilIndexLessThan(iLo);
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
