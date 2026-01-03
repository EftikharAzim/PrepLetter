/**
 * ============================================================================
 * LeetCode 18: 4Sum
 * https://leetcode.com/problems/4sum/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given an array of integers and a target value, find all unique quadruplets
 * that add up to the target. Each quadruplet must not repeat in the result.
 * 
 * Example:
 *   Input:  nums = [1, 0, -1, 0, -2, 2], target = 0
 *   Output: [[-2, -1, 1, 2], [-2, 0, 0, 2], [-1, 0, 0, 1]]
 * 
 * ============================================================================
 * APPROACHES COVERED:
 *   1. Sort + Two Pointer (O(n³) time, O(1) extra space) — RECOMMENDED
 *   2. HashMap with Pair Sums (O(n²) build, O(n²*k) search)
 *   3. Generalized kSum (see kSum.cpp)
 * 
 * ⚠️ CRITICAL: Use long long for sum to avoid integer overflow!
 * 
 * ============================================================================
 */

#include <vector>
#include <set>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
using namespace std;


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 1: Sort + Two Pointer (Optimal)
// ═══════════════════════════════════════════════════════════════════════════
// 
// TIME: O(n³), SPACE: O(log n) for sorting
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionTwoPointer {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        vector<vector<int>> result;
        int n = nums.size();

        if (n < 4) return result;

        sort(nums.begin(), nums.end());

        for (int i = 0; i < n - 3; ++i) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            for (int j = i + 1; j < n - 2; ++j) {
                if (j > i + 1 && nums[j] == nums[j - 1]) continue;

                int left = j + 1, right = n - 1;

                while (left < right) {
                    // Use long long to prevent overflow!
                    long long sum = static_cast<long long>(nums[i]) + nums[j] +
                                    nums[left] + nums[right];

                    if (sum == target) {
                        result.push_back({nums[i], nums[j], nums[left], nums[right]});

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
        }
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: HashMap with Pair Sums
// ═══════════════════════════════════════════════════════════════════════════
// 
// TIME: O(n² * k) where k is average pairs per sum bucket
// SPACE: O(n²) for the hash map of pairs
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionHashMap {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        unordered_map<int, vector<pair<int, int>>> pairSum;
        vector<vector<int>> result;
        set<vector<int>> seen;
        int n = nums.size();

        if (n < 4) return result;

        sort(nums.begin(), nums.end());

        // Store all pair sums
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int sum = nums[i] + nums[j];
                pairSum[sum].push_back({i, j});
            }
        }

        // Check combinations
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int remain = target - nums[i] - nums[j];
                if (pairSum.count(remain)) {
                    for (auto& [k, l] : pairSum[remain]) {
                        if (j < k) {
                            vector<int> quad = {nums[i], nums[j], nums[k], nums[l]};
                            sort(quad.begin(), quad.end());
                            if (seen.insert(quad).second) {
                                result.push_back(quad);
                            }
                        }
                    }
                }
            }
        }

        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 3: Optimized HashMap with String Keys
// ═══════════════════════════════════════════════════════════════════════════

class SolutionHashMapOptimized {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        unordered_map<int, vector<pair<int, int>>> pairSum;
        unordered_set<string> seenKeys;
        vector<vector<int>> result;
        int n = nums.size();

        if (n < 4) return result;
        sort(nums.begin(), nums.end());

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int sum = nums[i] + nums[j];
                pairSum[sum].emplace_back(i, j);
            }
        }

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int remain = target - nums[i] - nums[j];
                if (pairSum.count(remain)) {
                    for (auto& [k, l] : pairSum[remain]) {
                        if (j < k) {
                            vector<int> quad = {nums[i], nums[j], nums[k], nums[l]};
                            string key = to_string(nums[i]) + "#" + to_string(nums[j]) + "#" +
                                         to_string(nums[k]) + "#" + to_string(nums[l]);
                            if (seenKeys.insert(key).second) {
                                result.push_back(quad);
                            }
                        }
                    }
                }
            }
        }

        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: 4SUM
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⚠️ CRITICAL: INTEGER OVERFLOW                                           │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ When summing 4 integers, result can overflow int32!                     │
// │ Example: nums = [1000000000, 1000000000, 1000000000, 1000000000]         │
// │ Sum = 4 billion, which overflows int32 (max ~2.1 billion)               │
// │                                                                         │
// │ SOLUTION: Cast first element to long long before summing                │
// │   long long sum = (long long)nums[i] + nums[j] + nums[k] + nums[l];     │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Array with fewer than 4 elements → return empty                      │
// │ 2. All same numbers [2,2,2,2,2] with target=8 → [[2,2,2,2]]             │
// │ 3. Large values causing overflow (see above!)                           │
// │ 4. Target is negative                                                   │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC1:   Two Sum                                                          │
// │ LC15:  3Sum                                                             │
// │ LC16:  3Sum Closest                                                     │
// │ LC454: 4Sum II (different! uses hash map for two-array sum)             │
// │ Custom: kSum (generalization)                                           │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Can you generalize to kSum?"                                        │
// │ A: Yes! Recursively fix one number, reduce to (k-1)Sum. Base case is    │
// │    2Sum with two pointers. Time: O(n^(k-1)).                            │
// │                                                                         │
// │ Q: "Why not use 4 nested loops?"                                        │
// │ A: That's O(n⁴). By sorting and using two-pointer for inner two loops,  │
// │    we reduce to O(n³).                                                  │
// │                                                                         │
// │ Q: "How does the HashMap approach work?"                                │
// │ A: Precompute all pair sums. For each pair (i,j), look up target minus  │
// │    their sum. Must ensure indices don't overlap.                        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ 4SUM = 3SUM with one more outer loop                                    │
// │                                                                         │
// │ PATTERN:                                                                │
// │   sort(nums)                                                            │
// │   for i in 0..n-4:                                                      │
// │       skip if duplicate                                                 │
// │       for j in i+1..n-3:                                                │
// │           skip if duplicate                                             │
// │           two-pointer on [j+1, n-1]                                     │
// │           handle duplicates after match                                 │
// │                                                                         │
// │ DON'T FORGET: long long for sum!                                        │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════