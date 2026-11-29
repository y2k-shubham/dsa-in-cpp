// LeetCode-WeeklyContest-530: https://leetcode.com/contest/weekly-contest-530/problems/count-valid-k-distance-strings/
// not as easy as it appears : the more you think, the more you get confused

#include <algorithm>
#include <cassert>

using namespace std;

#define DIVISOR 1000000007
#define NUM_CHARS 26

class Solution {
private:
    // --- common helper ---

    long long calcCombins(int numChars, int multiplier) {
        long long combins = 1;

        for (int i = 1; i <= numChars; i++) {
            combins *= multiplier;
            combins %= DIVISOR;
        }

        return combins;
    }

    // --- first k chars helper ---

    long long calcCombinsFirstKChars(int k) {
        return calcCombins(k, NUM_CHARS);
    }

    // --- remaining chars helper ---

    long long calcCombinsRemChars(int n, int k) {
        int numChars = max(0, n - k);
        return (numChars <= 0) ? 1 : calcCombins(numChars, NUM_CHARS - 1);
    }

public:
    friend class SolutionTest;

    int countValidStrings(int n, int k) {
        long long combins1 = calcCombinsFirstKChars(k);
        long long combins2 = calcCombinsRemChars(n, k);

        long long combins = (combins1 * combins2) % DIVISOR;
        return (int) combins;
    }
};

class SolutionTest {
public:
    void testCountValidStrings() {
        Solution soln = Solution();
        int nIn, kIn;
        int outExpected, outComputed;

        nIn = 3;
        kIn = 1;
        outExpected = 16250;
        outComputed = soln.countValidStrings(nIn, kIn);
        assert(outExpected == outComputed);

        nIn = 3;
        kIn = 2;
        outExpected = 16900;
        outComputed = soln.countValidStrings(nIn, kIn);
        assert(outExpected == outComputed);

        nIn = 4;
        kIn = 2;
        outExpected = 422500;
        outComputed = soln.countValidStrings(nIn, kIn);
        assert(outExpected == outComputed);
    }
};

int main() {
    SolutionTest solnTest = SolutionTest();

    solnTest.testCountValidStrings();

    return 0;
}
