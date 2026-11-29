// LeetCode-WeeklyContest-530: https://leetcode.com/contest/weekly-contest-530/problems/find-the-mirror-exception/

#include <vector>
#include <unordered_set>

using namespace std;

class Solution {
private:
    int getReversedNum(int num) {
        int revNum = 0;

        while (num > 0) {
            int dig = num % 10;
            num /= 10;
            revNum = (revNum * 10) + dig;
        }

        return revNum;
    }

public:
    int findMirrorException(vector<int>& numsVec) {
        unordered_set <int> numsSet(numsVec.begin(), numsVec.end());

        for (int num : numsSet) {
            int revNum = getReversedNum(num);
            if (numsSet.find(revNum) == numsSet.end()) {
                return num;
            }
        }

        return -1;
    }
};
