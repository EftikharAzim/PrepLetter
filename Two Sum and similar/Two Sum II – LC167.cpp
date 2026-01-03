/**
 * ============================================================================
 * LeetCode 167: Two Sum II - Input Array Is Sorted
 * https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given a sorted array of integers and a target value, find the indices
 * (1-based) of two numbers that add up to the target. Assume exactly one
 * solution exists, and you cannot use the same element twice.
 * 
 * ============================================================================
 * KEY DIFFERENCE FROM TWO SUM I:
 *   - Array is SORTED → enables O(1) space two-pointer approach
 *   - Returns 1-based indices (not 0-based)
 * ============================================================================
 */

#include <vector>
#include <unordered_map>
using namespace std;


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 1: Two Pointer (Optimal for sorted array)
// ═══════════════════════════════════════════════════════════════════════════
// 
// TIME: O(n) — single pass with two pointers
// SPACE: O(1) — constant extra space
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionTwoPointer {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0;
        int right = numbers.size() - 1;

        while (left < right) {
            int sum = numbers[left] + numbers[right];

            if (sum > target)
                right--;
            else if (sum < target)
                left++;
            else
                return {left + 1, right + 1};  // 1-based indices
        }

        return {};  // Should not reach here if solution guaranteed
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: HashMap (Works but doesn't leverage sorted property)
// ═══════════════════════════════════════════════════════════════════════════
// 
// TIME: O(n), SPACE: O(n)
// 
// NOTE: This approach works on unsorted arrays too, but wastes the sorted
// property. Interviewer may push back if you use this first.
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionHashMap {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        unordered_map<int, int> seen;

        for (int i = 0; i < (int)numbers.size(); ++i) {
            int complement = target - numbers[i];

            if (seen.count(complement)) {
                return {seen[complement] + 1, i + 1};  // 1-based indices
            }

            seen[numbers[i]] = i;
        }

        return {};
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: TWO SUM II
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Target is sum of first and last elements                             │
// │ 2. Two elements only → trivial case                                     │
// │ 3. Negative numbers in array (two-pointer still works!)                 │
// │ 4. Duplicate values in array (doesn't affect algorithm)                 │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC1:   Two Sum (unsorted, use hashmap)                                  │
// │ LC15:  3Sum (extends two-pointer)                                       │
// │ LC16:  3Sum Closest                                                     │
// │ LC18:  4Sum                                                             │
// │ LC11:  Container With Most Water (similar two-pointer logic)            │
// │ LC653: Two Sum IV - Input is a BST                                      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why does two-pointer work here?"                                    │
// │ A: Array is sorted. If sum > target, moving right pointer decreases     │
// │    sum. If sum < target, moving left pointer increases sum.             │
// │                                                                         │
// │ Q: "What if the array wasn't sorted?"                                   │
// │ A: Use HashMap approach (LC1), or sort first then two-pointer.          │
// │    Sorting adds O(n log n) overhead.                                    │
// │                                                                         │
// │ Q: "What if there are multiple solutions?"                              │
// │ A: Problem guarantees one solution. For all solutions, continue after   │
// │    finding first match instead of returning.                            │
// │                                                                         │
// │ Q: "Can you use binary search?"                                         │
// │ A: Yes, fix one element, binary search for complement. O(n log n) time. │
// │    Two-pointer is better at O(n).                                       │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ TWO POINTER PATTERN (sorted array):                                     │
// │   left = 0, right = n-1                                                 │
// │   while left < right:                                                   │
// │       sum = arr[left] + arr[right]                                      │
// │       if sum == target: return [left, right]                            │
// │       elif sum < target: left++    ← need larger sum                    │
// │       else: right--                ← need smaller sum                   │
// │                                                                         │
// │ WHEN TO USE WHICH:                                                      │
// │   Sorted array → Two Pointer (O(1) space)                               │
// │   Unsorted array → HashMap (O(n) space)                                 │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════