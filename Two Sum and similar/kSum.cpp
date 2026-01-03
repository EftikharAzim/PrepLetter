/**
 * ============================================================================
 * Generalized kSum Problem
 * ============================================================================
 * 
 * PROBLEM PATTERN:
 * Given an array of integers, a target value, and k, find all unique k-tuples
 * that sum to the target. This generalizes 2Sum, 3Sum, 4Sum, etc.
 * 
 * ============================================================================
 * APPROACH: Recursive Reduction
 * ============================================================================
 * 
 * CORE IDEA:
 *   kSum(nums, target, k) = 
 *       for each num: num + (k-1)Sum(remaining, target-num, k-1)
 *   
 *   Base case: k=2, use two-pointer technique
 * 
 * TIME COMPLEXITY: O(n^(k-1))
 *   - k-2 nested loops (recursion levels) each O(n)
 *   - Base case 2Sum is O(n) with two pointers
 *   - Total: O(n^(k-1))
 * 
 * SPACE COMPLEXITY: O(k) for recursion depth + O(output) for results
 * 
 * ============================================================================
 * PRUNING OPTIMIZATIONS:
 *   - Skip duplicates at each level
 *   - Early exit if smallest k numbers > target
 *   - Early exit if largest k numbers < target
 * ============================================================================
 */

#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

class Solution {
public:
    /**
     * Recursive kSum to find all unique k-tuples that sum to target.
     * Array must be SORTED before calling.
     */
    vector<vector<int>> kSum(vector<int>& nums, int target, int k, int start = 0) {
        vector<vector<int>> res;

        if (k == 2) {
            // Base case: Two-pointer
            int left = start, right = nums.size() - 1;
            while (left < right) {
                int sum = nums[left] + nums[right];
                if (sum == target) {
                    res.push_back({nums[left], nums[right]});
                    while (left < right && nums[left] == nums[left + 1]) left++;
                    while (left < right && nums[right] == nums[right - 1]) right--;
                    left++;
                    right--;
                }
                else if (sum < target) {
                    left++;
                }
                else {
                    right--;
                }
            }
        }
        else {
            // Recursive case: fix one number, solve (k-1)Sum
            for (int i = start; i < (int)nums.size() - k + 1; ++i) {
                // Skip duplicates
                if (i > start && nums[i] == nums[i - 1]) continue;

                // Early pruning: if smallest k numbers > target, break
                if ((long long)nums[i] * k > target) break;
                // Early pruning: if largest k numbers < target, continue
                if ((long long)nums.back() * k < target) continue;

                vector<vector<int>> temp = kSum(nums, target - nums[i], k - 1, i + 1);
                for (auto& vec : temp) {
                    vec.insert(vec.begin(), nums[i]);
                    res.push_back(vec);
                }
            }
        }

        return res;
    }

    // Wrapper for 4Sum
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        return kSum(nums, target, 4);
    }

    // Wrapper for 5Sum
    vector<vector<int>> fiveSum(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        return kSum(nums, target, 5);
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: kSUM GENERALIZATION
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ WHEN IS THIS ASKED?                                                     │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ After you solve 3Sum or 4Sum well, interviewer may ask:                 │
// │ "Can you generalize to kSum?" or "What's the pattern here?"             │
// │                                                                         │
// │ Showing you understand the recursive structure demonstrates strong      │
// │ problem-solving ability and pattern recognition.                        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHTS                                                            │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. RECURSIVE REDUCTION: kSum → (k-1)Sum → ... → 2Sum                    │
// │ 2. BASE CASE: 2Sum with two pointers on sorted array                    │
// │ 3. MUST SORT FIRST to enable two-pointer and duplicate handling         │
// │ 4. PRUNING is critical for practical performance                        │
// │ 5. Use long long for sums when k is large (overflow risk)               │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMPLEXITY TABLE                                                        │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │   k  │  Time        │  Space                                            │
// │ ─────┼──────────────┼──────────────                                     │
// │   2  │  O(n)        │  O(1)                                             │
// │   3  │  O(n²)       │  O(1)                                             │
// │   4  │  O(n³)       │  O(1)                                             │
// │   k  │  O(n^(k-1))  │  O(k) recursion                                   │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ kSum(nums, target, k, start):                                           │
// │   if k == 2:                                                            │
// │       two-pointer on nums[start:]                                       │
// │   else:                                                                 │
// │       for i in start to n-k:                                            │
// │           skip duplicates                                               │
// │           for each result in kSum(target-nums[i], k-1, i+1):            │
// │               prepend nums[i]                                           │
// │                                                                         │
// │ ALWAYS SORT BEFORE CALLING!                                             │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════