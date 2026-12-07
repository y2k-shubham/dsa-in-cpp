// LeetCode BiWeekly-Contest-197: https://leetcode.com/contest/biweekly-contest-197/problems/time-needed-to-receive-candy/
// wrong / incomplete
// quite hard : too many edge cases

#include <cassert>
#include <cstdio>
#include <iostream>

using namespace std;

#define CLOCK_STEP 5
#define NUM_CANDIES_FOR_ALL 12
#define NUM_CANDIES_FOR_CHILDREN 8
#define NUM_CANDIES_FOR_ADULTS 4

class Solution {
private:

public:
    friend class SolutionTest;

    int candyDistribution(int numAdults, int numChildren) {


        int time = 0;
        int remAdults = numAdults;
        int remChildren = numChildren;

        while (true) {
            int remCandies = NUM_CANDIES_FOR_ALL;

            if (remChildren < NUM_CANDIES_FOR_CHILDREN) {
                // are remaining candies more than remaining children?
                return time;
            }

            // calculate no of candies given to children
            int numCandiesGivenToChildren = min(remCandies, min(NUM_CANDIES_FOR_CHILDREN, remChildren));
            // give candies to children
            remCandies -= numCandiesGivenToChildren;
            if (remCandies < 0) {
                // sanity check : should never occur
                return INT_MAX;
            }

            //  update remaining children
            remChildren -= numCandiesGivenToChildren;
            if (remChildren < 0) {
                // sanity check : should never occur
                return INT_MAX;
            }

            // calculate no of candies given to children
            int numCandiesGivenToAdults = min(remCandies, min(remAdults, NUM_CANDIES_FOR_ADULTS));
            // if (remCandies > numCandiesGivenToAdults) {
            //     // are remaining candies more than remaining adults? sanity check: should never occur
            //     return time;
            // }

            // give candies to adults
            remCandies -= numCandiesGivenToAdults;
            if (remCandies < 0) {
                // sanity check : should never occur
                return INT_MAX;
            }
            // if (remCandies > 0) {
            //     // sanity check : should never occur
            //     return time;
            // }
            //  update remaining adults
            remChildren -= numCandiesGivenToChildren;

            // increment time
            time += CLOCK_STEP;
        }

        return time;
    }
};

class SolutionTest {
public:
    void testCandyDistribution() {
        Solution soln = Solution();
        int numAdultsIn, numChildrenIn;
        int timeOutExpected, timeOutComputed;

        numAdultsIn = 9;
        numChildrenIn = 15;
        timeOutExpected = 5;
        timeOutComputed = soln.candyDistribution(numAdultsIn, numChildrenIn);
        assert(timeOutExpected == timeOutComputed);

        numAdultsIn = 6;
        numChildrenIn = 16;
        timeOutExpected = 5;
        timeOutComputed = soln.candyDistribution(numAdultsIn, numChildrenIn);
        // printf("expected=%d, computed=%d\n", timeOutExpected, timeOutComputed);
        assert(timeOutExpected == timeOutComputed);

        numAdultsIn = 7;
        numChildrenIn = 3;
        timeOutExpected = 0;
        timeOutComputed = soln.candyDistribution(numAdultsIn, numChildrenIn);
        assert(timeOutExpected == timeOutComputed);

        numAdultsIn = 4;
        numChildrenIn = 8;
        timeOutExpected = 5;
        timeOutComputed = soln.candyDistribution(numAdultsIn, numChildrenIn);
        assert(timeOutExpected == timeOutComputed);

        numAdultsIn = 0;
        numChildrenIn = 12;
        timeOutExpected = 5;
        timeOutComputed = soln.candyDistribution(numAdultsIn, numChildrenIn);
        assert(timeOutExpected == timeOutComputed);
    }
};

int main() {
    SolutionTest solnTest = SolutionTest();

    solnTest.testCandyDistribution();

    return 0;
}
