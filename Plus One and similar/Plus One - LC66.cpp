/*
Plus One - LeetCode 66

Problem Description:
You are given a large integer represented as an integer array digits, where each digits[i] is 
the ith digit of the integer. The digits are ordered from most significant to least significant 
in left-to-right order. The large integer does not contain any leading zeros.

Increment the large integer by one and return the resulting array of digits.

Examples:
Example 1:
Input: digits = [1,2,3]
Output: [1,2,4]
Explanation: The array represents the integer 123. Incrementing by one gives 123 + 1 = 124.
Thus, the result should be [1,2,4].

Example 2:
Input: digits = [4,3,2,1]
Output: [4,3,2,2]
Explanation: The array represents the integer 4321. Incrementing by one gives 4321 + 1 = 4322.
Thus, the result should be [4,3,2,2].

Example 3:
Input: digits = [9]
Output: [1,0]
Explanation: The array represents the integer 9. Incrementing by one gives 9 + 1 = 10.
Thus, the result should be [1,0].

Example 4:
Input: digits = [9,9,9]
Output: [1,0,0,0]
Explanation: The array represents the integer 999. Incrementing by one gives 999 + 1 = 1000.
Thus, the result should be [1,0,0,0].

Constraints:
• 1 <= digits.length <= 100
• 0 <= digits[i] <= 9
• digits does not contain any leading zeros except for the number 0 itself.

Approach: Simulate Manual Addition
- Process digits from right to left (least to most significant)
- Handle carry propagation like manual arithmetic
- Two cases:
  1. Normal case: digit < 9, just increment and return
  2. Carry case: digit = 9, set to 0 and continue (carry over)
- Special case: all digits were 9, need to add new leading 1

Time Complexity: O(n) where n is number of digits
Space Complexity: O(1) extra space (modifies input), O(n) if we count output
*/

/**
 * ============================================================================
 * LeetCode 66: Plus One
 * https://leetcode.com/problems/plus-one/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given a large integer represented as an array of digits, increment the
 * large integer by one and return the resulting array of digits.
 * 
 * Examples:
 *   [1, 2, 3] → [1, 2, 4]
 *   [9, 9, 9] → [1, 0, 0, 0]
 * 
 * ============================================================================
 * APPROACH: Right-to-Left Carry Simulation
 * ============================================================================
 * 
 * INTUITION:
 *   Start from rightmost digit, add 1 with carry.
 *   If digit < 9: increment and return (no further carry).
 *   If digit == 9: set to 0, carry continues.
 *   If all 9s: need to prepend 1.
 * 
 * TIME: O(n), SPACE: O(1) or O(n) for the all-9s case
 * 
 * ============================================================================
 */

#include <vector>
using namespace std;

class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        int n = digits.size();
        
        // Process from right to left
        for (int i = n - 1; i >= 0; --i) {
            if (digits[i] < 9) {
                // No carry needed, just increment and return
                ++digits[i];
                return digits;
            }
            // Digit is 9, becomes 0 and carry continues
            digits[i] = 0;
        }
        
        // If we reach here, all digits were 9 (e.g., 999 → 1000)
        digits.insert(digits.begin(), 1);
        return digits;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: PLUS ONE
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⚠️ CRITICAL EDGE CASE: ALL 9s                                           │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Input:  [9, 9, 9]                                                       │
// │ Output: [1, 0, 0, 0]                                                    │
// │                                                                         │
// │ This is the ONLY case where the result has more digits than input!     │
// │ Must handle this with insert or resize.                                 │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Single digit [5] → [6]                                               │
// │ 2. Single 9 [9] → [1, 0]                                                │
// │ 3. Trailing 9s [1, 2, 9] → [1, 3, 0]                                    │
// │ 4. All 9s [9, 9, 9] → [1, 0, 0, 0]                                      │
// │ 5. No carry needed [1, 2, 3] → [1, 2, 4]                                │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC2:   Add Two Numbers (linked list)                                    │
// │ LC67:  Add Binary                                                       │
// │ LC43:  Multiply Strings                                                 │
// │ LC415: Add Strings                                                      │
// │ LC369: Plus One Linked List (premium)                                   │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What about adding k instead of 1?"                                  │
// │ A: Same logic but start with carry = k, not 1. Process digit by digit.  │
// │                                                                         │
// │ Q: "How would you do this with a linked list?"                          │
// │ A: Reverse list, process like array, reverse back. Or use recursion.    │
// │    (LC369: Plus One Linked List)                                        │
// │                                                                         │
// │ Q: "Why insert at beginning vs resize + shift?"                         │
// │ A: Insert is cleaner. For all-9s, you could also: set all to 0, resize  │
// │    to n+1, set first digit to 1.                                        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN:                                                                │
// │   for i from n-1 to 0:                                                  │
// │       if digits[i] < 9:                                                 │
// │           digits[i]++                                                   │
// │           return digits    ← early return, no carry                     │
// │       digits[i] = 0        ← was 9, now 0, carry continues              │
// │   insert 1 at front        ← all 9s case                                │
// │                                                                         │
// │ MEMORY TRICK: "If not 9, increment and done. If 9, zero and continue."  │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════