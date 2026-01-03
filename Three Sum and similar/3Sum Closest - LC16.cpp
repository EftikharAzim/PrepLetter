/**
 * ============================================================================
 * LeetCode 16: 3Sum Closest
 * https://leetcode.com/problems/3sum-closest/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given an array of integers and a target value, find the sum of three integers
 * in the array that is closest to the target. Return that closest sum.
 * 
 * Example:
 *   Input:  nums = [-1, 2, 1, -4], target = 1
 *   Output: 2  (because -1 + 2 + 1 = 2, which is closest to target 1)
 * 
 * ============================================================================
 * APPROACH: Sort + Two Pointer
 * ============================================================================
 * 
 * Same pattern as 3Sum, but instead of looking for exact match:
 *   - Track the closest sum seen so far
 *   - Move pointers based on comparison to target
 *   - If exact match found, return immediately
 * 
 * TIME: O(n²) — O(n log n) sort + O(n²) two-pointer
 * SPACE: O(log n) for sorting
 * 
 * ============================================================================
 */

#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        int n = nums.size();
        if (n < 3) return 0;

        int closestGap = INT_MAX;
        int closestSum = 0;

        sort(nums.begin(), nums.end());

        for (int i = 0; i < n - 2; ++i) {
            int left = i + 1;
            int right = n - 1;

            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];

                // If exact match, return immediately
                if (sum == target) {
                    return sum;
                }

                // Update closest sum if current is closer
                if (abs(sum - target) < closestGap) {
                    closestGap = abs(sum - target);
                    closestSum = sum;
                }

                // Move pointers based on comparison with target
                if (sum > target) {
                    --right;
                } else {
                    ++left;
                }
            }
        }

        return closestSum;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: 3SUM CLOSEST
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Exactly 3 elements → only one possible sum                           │
// │ 2. Target is achievable exactly → early return                          │
// │ 3. All elements same → sum = 3 * element                                │
// │ 4. Very large or small target (outside possible range)                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC15:  3Sum (find triplets summing to zero)                             │
// │ LC259: 3Sum Smaller (count triplets less than target)                   │
// │ LC18:  4Sum                                                             │
// │ Custom: kSum Closest (generalization)                                   │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "How is this different from 3Sum?"                                   │
// │ A: 3Sum finds exact matches and returns all triplets. 3Sum Closest      │
// │    tracks minimum difference and returns one sum.                       │
// │                                                                         │
// │ Q: "Why can we return immediately on exact match?"                      │
// │ A: If sum == target, the difference is 0, which can't be beaten.        │
// │                                                                         │
// │ Q: "Can you extend to 4Sum Closest, kSum Closest?"                      │
// │ A: Yes, use recursive reduction like kSum. Track closest at each level. │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN (same as 3Sum, but track closest):                              │
// │   sort(nums)                                                            │
// │   closestSum = first triplet sum                                        │
// │   for i in 0..n-3:                                                      │
// │       left = i+1, right = n-1                                           │
// │       while left < right:                                               │
// │           sum = nums[i] + nums[left] + nums[right]                      │
// │           if sum == target: return sum  ← exact match!                  │
// │           if |sum - target| < |closestSum - target|:                    │
// │               closestSum = sum                                          │
// │           if sum < target: left++                                       │
// │           else: right--                                                 │
// │                                                                         │
// │ KEY DIFFERENCE FROM 3SUM: No duplicate handling needed!                 │
// │   We only return one sum, so duplicates don't matter.                   │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════