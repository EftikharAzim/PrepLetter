#include <vector>
#include <algorithm>
#include <climits>
#include <cmath>
#include <numeric>
using namespace std;

/**
 * ============================================================================
 * Generalized kSum Closest Problem
 * ============================================================================
 * 
 * PROBLEM PATTERN:
 * Given an array, target, and k, find the sum of k integers that is closest 
 * to the target. Generalizes 2Sum Closest, 3Sum Closest, etc.
 * 
 * ============================================================================
 * APPROACH: Recursive Reduction with Closest Tracking
 * ============================================================================
 * 
 * CORE IDEA:
 *   kSumClosest(nums, target, k) = 
 *       for each num: track closest of num + (k-1)SumClosest(remaining)
 *   
 *   Base case: k=2, use two-pointer technique tracking closest
 * 
 * TIME: O(n^(k-1))   SPACE: O(k) for recursion
 * 
 * ============================================================================
 */

class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        return kSumClosest(nums, target, 3);
    }

    int kSumClosest(vector<int>& nums, int target, int k) {
        sort(nums.begin(), nums.end());
        result = 0;
        closestDiff = INT_MAX;
        helper(nums, 0, k, target, 0);
        return result;
    }

private:
    int result;
    int closestDiff;

    void helper(const vector<int>& nums, int start, int k, int target, int currentSum) {
        int n = nums.size();

        // Base case: 2Sum Closest using two pointers
        if (k == 2) {
            int left = start;
            int right = n - 1;
            while (left < right) {
                int sum = nums[left] + nums[right];
                int total = currentSum + sum;
                int diff = abs(target - total);

                if (diff < closestDiff) {
                    closestDiff = diff;
                    result = total;
                }

                if (total < target)
                    ++left;
                else
                    --right;
            }
            return;
        }

        // Recursive case
        for (int i = start; i <= n - k; ++i) {
            if (i > start && nums[i] == nums[i - 1])
                continue;

            helper(nums, i + 1, k - 1, target, currentSum + nums[i]);
        }
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: kSUM CLOSEST
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ WHEN IS THIS ASKED?                                                     │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ After solving 3Sum Closest, interviewer may ask:                        │
// │ "How would you generalize this to k elements?"                          │
// │                                                                         │
// │ This demonstrates understanding of:                                     │
// │ - Recursive problem decomposition                                       │
// │ - Maintaining state across recursion (closest tracking)                 │
// │ - Time complexity analysis of recursive algorithms                      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHTS                                                            │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Same recursive structure as kSum (find exact)                        │
// │ 2. Track closestDiff and result across all recursive calls              │
// │ 3. Base case is 2Sum Closest with two-pointer                           │
// │ 4. Class members (result, closestDiff) avoid passing by reference       │
// │ 5. No early return on exact match needed (but can optimize)             │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN (modify kSum to track closest):                                 │
// │   1. Use class variables for closestDiff and result                     │
// │   2. Base case (k=2): two-pointer, update if |sum-target| < closestDiff │
// │   3. Recursive case: fix one number, recurse with k-1                   │
// │   4. Skip duplicates for efficiency (optional for closest)              │
// │                                                                         │
// │ KEY DIFFERENCE FROM kSUM:                                               │
// │   - kSum: return vector of all exact matches                            │
// │   - kSum Closest: return single closest sum (track minimum diff)        │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════