/**
 * ============================================================================
 * LeetCode 15: 3Sum
 * https://leetcode.com/problems/3sum/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given an array of integers, find all unique triplets in the array which 
 * sum to zero. The solution set must not contain duplicate triplets.
 * 
 * Example:
 *   Input:  nums = [-1, 0, 1, 2, -1, -4]
 *   Output: [[-1, -1, 2], [-1, 0, 1]]
 * 
 * ============================================================================
 * APPROACH 1: Sort + Two Pointer (Optimal)
 * ============================================================================
 * 
 * INTUITION:
 *   1. Sort the array
 *   2. Fix one number (iterate with i)
 *   3. Use two-pointer technique to find pairs that sum to -nums[i]
 *   4. Skip duplicates at every level to avoid repeated triplets
 * 
 * TIME: O(n²)  — O(n log n) sort + O(n²) two-pointer
 * SPACE: O(log n) for sorting (excluding output)
 * 
 * ============================================================================
 */

#include <vector>
#include <set>
#include <algorithm>
#include <unordered_set>
using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 1: Sort + Two Pointer (Optimal)
// ═══════════════════════════════════════════════════════════════════════════

class SolutionTwoPointer {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> result;

        // Sort the input to use two-pointer and skip duplicates
        sort(nums.begin(), nums.end());

        for (int i = 0; i < (int)nums.size() - 2; ++i) {
            // Skip duplicate values for the first number
            if (i > 0 && nums[i] == nums[i - 1])
                continue;

            int target = -nums[i];
            int left = i + 1;
            int right = nums.size() - 1;

            // Two-pointer search for the other two numbers
            while (left < right) {
                int curSum = nums[left] + nums[right];

                if (curSum == target) {
                    result.push_back({nums[i], nums[left], nums[right]});

                    // Skip duplicates for left and right
                    while (left < right && nums[left] == nums[left + 1])
                        left++;
                    while (left < right && nums[right] == nums[right - 1])
                        right--;

                    left++;
                    right--;
                }
                else if (curSum < target) {
                    left++;
                }
                else {
                    right--;
                }
            }
        }

        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: HashSet-based (Alternative)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Fix one number, use hash set to find complement pairs.
//   Uses set<vector<int>> for automatic deduplication.
// 
// TIME: O(n²), SPACE: O(n) for hash set
// 
// TRADE-OFF: Simpler logic but higher space usage.
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionHashSet {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        set<vector<int>> resultSet;

        // Sort array to help with duplicate triplet handling
        sort(nums.begin(), nums.end());

        for (int i = 0; i < (int)nums.size() - 2; ++i) {
            // Skip duplicate values for the first number
            if (i > 0 && nums[i] == nums[i - 1])
                continue;

            unordered_set<int> seen;

            for (int j = i + 1; j < (int)nums.size(); ++j) {
                int complement = -nums[i] - nums[j];

                if (seen.count(complement)) {
                    vector<int> triplet = {nums[i], complement, nums[j]};
                    sort(triplet.begin(), triplet.end());
                    resultSet.insert(triplet);
                }

                seen.insert(nums[j]);
            }
        }

        return vector<vector<int>>(resultSet.begin(), resultSet.end());
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: 3SUM
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Array with fewer than 3 elements → return empty                      │
// │ 2. All zeros [0, 0, 0] → [[0, 0, 0]]                                    │
// │ 3. No valid triplets → return empty                                     │
// │ 4. All same numbers [1,1,1,1] → check if 3*num == target                │
// │ 5. Duplicate handling — this is the MAIN difficulty of this problem    │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC1:   Two Sum (foundation problem)                                     │
// │ LC167: Two Sum II - Input Array Is Sorted (two-pointer intro)           │
// │ LC16:  3Sum Closest                                                     │
// │ LC259: 3Sum Smaller                                                     │
// │ LC18:  4Sum                                                             │
// │ Custom: kSum (generalization)                                           │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why do we need to sort?"                                            │
// │ A: Sorting enables two-pointer technique (O(n) search) and makes        │
// │    duplicate skipping straightforward.                                  │
// │                                                                         │
// │ Q: "How do you handle duplicates?"                                      │
// │ A: Skip if nums[i] == nums[i-1] for outer loop. After finding match,    │
// │    skip while nums[left] == nums[left+1] and nums[right] == nums[right-1].│
// │                                                                         │
// │ Q: "Can you solve without sorting?"                                     │
// │ A: Yes, use HashSet approach, but it's O(n) extra space and handling    │
// │    duplicates is trickier (need set<vector<int>>).                      │
// │                                                                         │
// │ Q: "Extend to 4Sum, kSum?"                                              │
// │ A: Recursive: fix one number, reduce to (k-1)Sum. Base case is 2Sum     │
// │    with two pointers. Overall O(n^(k-1)) time.                          │
// │                                                                         │
// │ Q: "What if target is not zero?"                                        │
// │ A: Same algorithm, just change target in two-pointer check.             │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ 3SUM PATTERN:                                                           │
// │   sort(nums)                                                            │
// │   for i in range(n-2):                                                  │
// │       if i > 0 and nums[i] == nums[i-1]: continue  ← skip dup           │
// │       left, right = i+1, n-1                                            │
// │       while left < right:                                               │
// │           sum = nums[i] + nums[left] + nums[right]                      │
// │           if sum == 0: record, skip dups, move both                     │
// │           elif sum < 0: left++                                          │
// │           else: right--                                                 │
// │                                                                         │
// │ KEY INSIGHT: Sorting transforms O(n³) brute force to O(n²)              │
// │                                                                         │
// │ DUPLICATE HANDLING: Skip at THREE places:                               │
// │   1. Outer loop (i)                                                     │
// │   2. Left pointer after match                                           │
// │   3. Right pointer after match                                          │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════