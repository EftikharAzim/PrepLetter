/**
 * ============================================================================
 * LeetCode 11: Container With Most Water
 * https://leetcode.com/problems/container-with-most-water/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given an array 'height' of non-negative integers representing vertical lines
 * on the x-axis, find two lines that together with the x-axis form a container
 * such that the container contains the most water.
 * 
 * VISUAL:
 *   |         |
 *   |    |    |    |
 *   |    |    |    |    |
 *   |____|____|____|____|____
 *   0    1    2    3    4
 * 
 * Area = min(height[left], height[right]) * (right - left)
 * 
 * ============================================================================
 * APPROACH: Two Pointer
 * ============================================================================
 * 
 * INTUITION:
 *   Start with widest container (left=0, right=n-1). Move the pointer pointing
 *   to the shorter line inward, hoping to find a taller line.
 * 
 * WHY MOVE THE SHORTER POINTER?
 *   The area is limited by the shorter height. Moving the taller pointer can
 *   only decrease or maintain width, never increase height limit. Moving the
 *   shorter pointer is our only chance to increase area.
 * 
 * TIME: O(n), SPACE: O(1)
 * 
 * ============================================================================
 */

#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maxArea(vector<int>& height) {
        int n = height.size();
        int left = 0;
        int right = n - 1;
        int maxArea = 0;

        while (left < right) {
            int area = min(height[right], height[left]) * (right - left);
            maxArea = max(maxArea, area);

            // Move the pointer with the shorter height inward
            if (height[left] < height[right]) {
                left++;
            } else {
                right--;
            }
        }

        return maxArea;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: CONTAINER WITH MOST WATER
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Array with only 2 elements → single container                        │
// │ 2. All heights are the same → any container has same area/width ratio   │
// │ 3. Strictly increasing or decreasing → optimal at some midpoint         │
// │ 4. One very tall line, others short → width matters more                │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC42:  Trapping Rain Water (DIFFERENT! uses stack or DP)                │
// │ LC167: Two Sum II (similar two-pointer on sorted array)                 │
// │ LC15:  3Sum (two-pointer technique)                                     │
// │ LC84:  Largest Rectangle in Histogram (monotonic stack)                 │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⚠️ COMMON CONFUSION: Container vs Trapping Rain Water                   │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Container With Most Water: Find ONE container (2 lines)                 │
// │   → Water stays BETWEEN two chosen lines                                │
// │   → Two-pointer, O(1) space                                             │
// │                                                                         │
// │ Trapping Rain Water: Calculate TOTAL water trapped across ALL gaps      │
// │   → Water on TOP of bars, blocked by left and right maxes               │
// │   → Needs DP, stack, or two-pointer with running max                    │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why move the shorter pointer?"                                      │
// │ A: Area = min(h1, h2) * width. The min limits area. Moving the taller   │
// │    pointer can only decrease width, never increase the limiting height. │
// │    Moving shorter pointer gives chance to find taller line.             │
// │                                                                         │
// │ Q: "Prove this greedy approach is correct"                              │
// │ A: At each step, we eliminate lines that can't be part of optimal       │
// │    solution. If we move shorter line's pointer, we might miss some      │
// │    containers — but they'd all be worse (same limiting height, smaller  │
// │    width).                                                               │
// │                                                                         │
// │ Q: "What if heights are equal?"                                         │
// │ A: Move either pointer. Both directions lose width equally, and neither │
// │    current height is more promising.                                    │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN:                                                                │
// │   left = 0, right = n-1                                                 │
// │   while left < right:                                                   │
// │       area = min(h[left], h[right]) * (right - left)                    │
// │       maxArea = max(maxArea, area)                                      │
// │       if h[left] < h[right]: left++                                     │
// │       else: right--                                                     │
// │                                                                         │
// │ MEMORY TRICK: "Move the SHORTER pointer"                                │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════