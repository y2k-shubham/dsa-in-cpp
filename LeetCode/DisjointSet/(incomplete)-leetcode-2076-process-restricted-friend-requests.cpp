// LeetCode-2076: https://leetcode.com/problems/process-restricted-friend-requests
// Companies: [Uber]
// incomplete

#include <unordered_set>
#include <vector>

using namespace std;

struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        return (static_cast<size_t>(p.first) << 32) ^ static_cast<size_t>(p.second);
    }
};

class Solution {
private:
    int numUnionGroups;
    unordered_map <int, int> personToGroupIdMap;
    unordered_map <int, unordered_set<int>> groupIdToPersonsMap;
    unordered_map <int, int> groupIdToParentGroupIdMap;
    unordered_map <pair <int, int>, bool, PairHash> groupIdPairsToCanUnionMap;
    unordered_map <int, unordered_set<int>> personToFriendRestrictionsMap;

    // ------- initialization -------

    void populateFriendsRestrictionsMap(vector<vector<int>>& restrictions) {
        for (vector <int> restriction : restrictions) {
            int person1 = restriction[0];
            int person2 = restriction[1];

            personToFriendRestrictionsMap[min(person1, person2)].insert(max(person1, person2));
        }
    }

    // ------- group -> root-group resolution -------

    int resolveRootGroup(int groupId) {
        bool hasParentGroupId = groupIdToParentGroupIdMap.contains(groupId);
        int parentGroupId = hasParentGroupId ? groupIdToParentGroupIdMap[groupId] : groupId;

        if (!hasParentGroupId || (parentGroupId == groupId)) {
            return groupId;
        }

        int rootGroupId = resolveRootGroup(parentGroupId);
        // caching
        groupIdToParentGroupIdMap[groupId] = rootGroupId;

        return rootGroupId;
    }

    bool doGroupsHaveSameRootGroup(int groupId1, int groupId2) {
        if (groupId1 == groupId2) {
            return true;
        }

        return resolveRootGroup(groupId1) == resolveRootGroup(groupId2);
    }

    // ------- person -> root-group resolution -------

    int resolvePersonRootGroup(int person) {
        if (personToGroupIdMap.contains(person)) {
            return resolveRootGroup(personToGroupIdMap[person]);
        }

        return person;
    }

    bool doPersonsHaveSameRootGroup(int person1, int person2) {
        if (person1 == person2) {
            return true;
        }

        return resolvePersonRootGroup(person1) == resolvePersonRootGroup(person2);
    }

    // ------- union decision making -------

    bool canUnionGroups(int groupId1, int groupId2) {
        if (doGroupsHaveSameRootGroup(groupId1, groupId2)) {
            return true;
        }

        int groupIdMin = min(groupId1, groupId2);
        int groupIdMax = max(groupId1, groupId2);
        pair <int, int> p1 = {groupIdMin, groupIdMax};

        if (groupIdPairsToCanUnionMap.contains(p1)) {
            // cached get
            return groupIdPairsToCanUnionMap[p1];
        }

        for (int person1 : groupIdToPersonsMap[groupId1]) {
            for (int person2 : groupIdToPersonsMap[groupId2]) {
                if (personToFriendRestrictionsMap[min(person1, person2)].contains(max(person1, person2))) {
                    // cache set
                    groupIdPairsToCanUnionMap[p1] = false;
                    return false;
                }
            }
        }

        return true;
    }

    bool canBeFriends(int person1, int person2) {
        if (personToFriendRestrictionsMap[min(person1, person2)].contains(max(person1, person2))) {
            // restrictions block
            return false;
        }

        bool isPerson1PartOfSomeGroup = personToGroupIdMap.contains(person1);
        bool isPerson2PartOfSomeGroup = personToGroupIdMap.contains(person2);

        if (!isPerson1PartOfSomeGroup || !isPerson2PartOfSomeGroup) {
            // either person1 or person2 (or both) isn't part of any friend-groups yet, so then they can become friends
            return true;
        }

        // they can be friends only if their groups can be 'union-ed'
        int group1 = resolvePersonRootGroup(person1);
        int group2 = resolvePersonRootGroup(person2);
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {

    }
};
