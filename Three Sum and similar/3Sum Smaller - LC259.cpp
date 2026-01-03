/**
 * ============================================================================
 * LeetCode 259: 3Sum Smaller (Premium)
 * https://www.lintcode.com/problem/3sum-smaller/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Count triplets (i, j, k) where i < j < k and nums[i] + nums[j] + nums[k] < target.
 * 
 * Example:
 *   Input:  nums = [-2, 0, 1, 3], target = 2
 *   Output: 2
 *   Explanation: (-2, 0, 1) and (-2, 0, 3) are the two triplets
 * 
 * ============================================================================
 * APPROACH: Sort + Two Pointer with Counting Trick
 * ============================================================================
 * 
 * KEY INSIGHT (different from 3Sum):
 *   When nums[i] + nums[left] + nums[right] < target:
 *   - ALL pairs from left to right-1 paired with right also work!
 *   - So we add (right - left) triplets at once, not just 1
 * 
 * TIME: O(n²), SPACE: O(log n) for sorting
 * 
 * ============================================================================
 */

#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int threeSumSmaller(vector<int>& nums, int target) {
        int n = nums.size();
        if (n < 3) return 0;

        int result = 0;
        sort(nums.begin(), nums.end());

        for (int i = 0; i < n - 2; ++i) {
            int left = i + 1;
            int right = n - 1;

            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];

                if (sum < target) {
                    // KEY INSIGHT: All pairs (left, left+1, ..., right-1) with right also work
                    result += (right - left);
                    ++left;
                } else {
                    --right;
                }
            }
        }

        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: 3SUM SMALLER
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: COUNTING TRICK                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ When sum < target with pointers at (i, left, right):                    │
// │                                                                         │
// │ Since array is sorted, if nums[left] + nums[right] < remaining_target,  │
// │ then nums[left] + nums[right-1] is also < remaining_target!             │
// │                                                                         │
// │ So we count ALL pairs from left to right-1:                             │
// │   result += (right - left)                                              │
// │                                                                         │
// │ This is what makes the algorithm O(n²) instead of O(n³).                │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Fewer than 3 elements → return 0                                     │
// │ 2. No valid triplets → return 0                                         │
// │ 3. All negative numbers                                                 │
// │ 4. Target is smaller than any possible triplet                          │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC15:  3Sum (find triplets summing to zero)                             │
// │ LC16:  3Sum Closest                                                     │
// │ LC611: Valid Triangle Number (similar counting trick!)                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why do we add (right - left) instead of 1?"                         │
// │ A: Because if sum < target with current left and right, then all        │
// │    elements between left and right-1 paired with current left will      │
// │    also satisfy sum < target (array is sorted, smaller values exist).   │
// │                                                                         │
// │ Q: "What about 3Sum Greater?"                                           │
// │ A: Same idea! When sum > target, count (right - left) and decrement     │
// │    right instead.                                                       │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN:                                                                │
// │   sort(nums)                                                            │
// │   for i in 0..n-3:                                                      │
// │       left = i+1, right = n-1                                           │
// │       while left < right:                                               │
// │           if sum < target:                                              │
// │               count += (right - left)  ← COUNT ALL VALID PAIRS          │
// │               left++                                                    │
// │           else:                                                         │
// │               right--                                                   │
// │                                                                         │
// │ MEMORY TRICK: "Smaller = count left-to-right, then move left"           │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════