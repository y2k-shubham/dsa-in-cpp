// LeetCode-2762: https://leetcode.com/problems/continuous-subarrays/
// Companies: [Amazon][Meta][Google][Microsoft][Bloomberg]

// NOT a conventional medium question; more like medium-hard

// This solution has been ripped off from LeetCode-1438 (reattempt-2 using dequeue): https://github.com/y2k-shubham/dsa-in-cpp/pull/1101
// we cheated by looking at LC editorial and then noticed that it was very similar to LC-1438 which we had submitted just a couple days ago

#include <vector>
#include <map>
#include <cassert>
#include <queue>
#include <utility>

using namespace std;

#define MAX_DIFF 2

class Solution {
private:
    vector <int> vec;
    int len;
    int limit;
    deque<pair <int, int>> maxDeque;
    deque<pair <int, int>> minDeque;
    long long numSubArrs;

    // ------- init -------

    void init(const vector<int>& nums, int limit) {
        this->limit = limit;
        this->vec = nums;
        this->len = nums.size();

        // clear both deques
        minDeque.clear();
        maxDeque.clear();

        this->numSubArrs = 0;
    }

    // ------- deque helpers -------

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

    int expandWindowTillLimitNotBreached(int iLo, int iHi) {
        while ((iHi < len) && (areDequesEmpty() || isLimitNotBreachedDuringWindowExpansion())) {
            iHi++;

            // count each subarray ending at iHi
            int crrSubArrLen = iHi - iLo + 1;
            numSubArrs += crrSubArrLen;

            if (iHi >= len) {
                break;
            }

            int incomingVal = vec[iHi];

            insertIntoMinDeque(iHi);
            insertIntoMaxDeque(iHi);
        }

        // all subarrays ending at last iHi (where limit got breached) must NOT be counted
        int crrSubArrLen = iHi - iLo + 1;
        numSubArrs -= crrSubArrLen;

        return iHi;
    }

    int shrinkWindowTillLimitBreached(int iLo, int iHi) {
        while ((iLo < iHi) && (!areDequesEmpty() && isLimitBreachedDuringWindowShrinking())) {
            int outgoingVal = vec[iLo];
            iLo++;

            popMinDequeUntilIndexLessThan(iLo);
            popMaxDequeUntilIndexLessThan(iLo);
        }

        if (iHi < len) {
            // after limit breach is restored, all subarrays starting at iLo and ending at iHi should be counted
            int crrSubArrLen = iHi - iLo + 1;
            numSubArrs += crrSubArrLen;
        }

        return iLo;
    }

public:
    friend class SolutionTest;

    long long continuousSubarrays(vector<int>& nums) {
        init(nums, MAX_DIFF);
        if (len <= 1) {
            return 1;
        }

        int iLo = 0;
        int iHi = -1;
        bool windowShifted = true;
        while ((max(iLo, iHi) < len) && windowShifted) {
            windowShifted = false;

            int iHiNew = expandWindowTillLimitNotBreached(iLo, iHi);
            if (iHi < iHiNew) {
                iHiNew = min(iHiNew, len);
                iHi = iHiNew;
                windowShifted = true;
            }

            int iLoNew = shrinkWindowTillLimitBreached(iLo, iHi);
            if (iLo < iLoNew) {
                iLo = iLoNew;
                windowShifted = true;
            }
        }

        return numSubArrs;
    }
};

class SolutionTest {
public:
    void testContinuousSubarrays() {
        Solution soln = Solution();
        vector <int> vecIn;
        int outExpected, outComputed;

        vecIn = {5, 4, 2, 4};
        outExpected = 8;
        outComputed = soln.continuousSubarrays(vecIn);
        assert(outExpected == outComputed);

        vecIn = {1, 2, 3};
        outExpected = 6;
        outComputed = soln.continuousSubarrays(vecIn);
        assert(outExpected == outComputed);

        vecIn = {65,66,67,66,66,65,64,65,65,64};
        outExpected = 43;
        outComputed = soln.continuousSubarrays(vecIn);
        assert(outExpected == outComputed);

        vecIn = {42,41,42,41,41,40,39,38};
        outExpected = 28;
        outComputed = soln.continuousSubarrays(vecIn);
        assert(outExpected == outComputed);
    }
};

int main() {
    SolutionTest solnTest = SolutionTest();

    solnTest.testContinuousSubarrays();

    return 0;
}

