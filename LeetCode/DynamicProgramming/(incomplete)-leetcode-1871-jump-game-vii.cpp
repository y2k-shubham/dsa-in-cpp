// LeetCode-1871: https://leetcode.com/problems/jump-game-vii/
// Incomplete

#include <vector>

using namespace std;

class Solution {
private:
    vector <int> build0ValsIdxVec(string& s) {
        int len = s.size();

        vector <int> zeroValsIdxVec;
        zeroValsIdxVec.push_back(0);

        for (int i = 1; i < len; i++) {
            if (s[i] == '0') {
                zeroValsIdxVec.push_back(i);
            }
        }

        return zeroValsIdxVec;
    }

public:
    bool canReach(string s, int minJump, int maxJump) {
        int len = s.size();
        if (s.at(len - 1) != '0') {
            // can't reach last index since its not 0
            return false;
        }

        vector <int> zeroValsIdxVec = build0ValsIdxVec(s);
    }
};
