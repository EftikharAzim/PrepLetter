/**
 * ============================================================================
 * LeetCode 67: Add Binary
 * https://leetcode.com/problems/add-binary/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given two binary strings a and b, return their sum as a binary string.
 * 
 * Examples:
 *   "11" + "1" = "100"
 *   "1010" + "1011" = "10101"
 * 
 * ============================================================================
 * APPROACH: Right-to-Left Addition with Carry
 * ============================================================================
 * 
 * INTUITION:
 *   Same as elementary school addition, but in base 2.
 *   Process from right to left, maintain carry.
 *   
 *   sum = digit_a + digit_b + carry
 *   result_digit = sum % 2
 *   carry = sum / 2
 * 
 * TIME: O(max(m, n)), SPACE: O(max(m, n)) for result
 * 
 * ============================================================================
 */

#include <string>
using namespace std;

class Solution {
public:
    string addBinary(string a, string b) {
        string result = "";
        int carry = 0;
        int i = a.size() - 1;
        int j = b.size() - 1;
        
        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;
            
            if (i >= 0) {
                sum += a[i] - '0';
                --i;
            }
            if (j >= 0) {
                sum += b[j] - '0';
                --j;
            }
            
            result = char(sum % 2 + '0') + result;
            carry = sum / 2;
        }
        
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: ADD BINARY
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: BINARY ADDITION TRUTH TABLE                                │
// ├─────────────────────────────────────────────────────────────────────────┤
// │   a   b   carry_in │ sum  carry_out                                     │
// │   0   0      0     │  0      0                                          │
// │   0   0      1     │  1      0                                          │
// │   0   1      0     │  1      0                                          │
// │   0   1      1     │  0      1                                          │
// │   1   0      0     │  1      0                                          │
// │   1   0      1     │  0      1                                          │
// │   1   1      0     │  0      1                                          │
// │   1   1      1     │  1      1                                          │
// │                                                                         │
// │ Formula: sum = (a + b + carry) % 2, carry = (a + b + carry) / 2         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Different length strings                                             │
// │ 2. One string is "0"                                                    │
// │ 3. Both strings are "0"                                                 │
// │ 4. Result has more digits than both inputs (carry at end)               │
// │ 5. Empty string (treat as "0" or handle separately)                     │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC2:   Add Two Numbers (linked list, base 10)                           │
// │ LC66:  Plus One                                                         │
// │ LC43:  Multiply Strings                                                 │
// │ LC415: Add Strings (base 10)                                            │
// │ LC371: Sum of Two Integers (no + operator, use bit manipulation)        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Can you do this using bit manipulation (XOR, AND)?"                 │
// │ A: Only if strings fit in integers. XOR gives sum without carry, AND    │
// │    shifted left gives carry. Repeat until carry is 0.                   │
// │                                                                         │
// │ Q: "What if you can't use + operator?" (LC371)                          │
// │ A: Use bit manipulation: a ^ b for sum, (a & b) << 1 for carry.         │
// │    Iterate until carry is 0.                                            │
// │                                                                         │
// │ Q: "How would you extend to base N?"                                    │
// │ A: Same algorithm! Just use % N and / N instead of % 2 and / 2.         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN:                                                                │
// │   i = a.size() - 1, j = b.size() - 1                                    │
// │   carry = 0                                                             │
// │   while i >= 0 OR j >= 0 OR carry:                                      │
// │       sum = carry                                                       │
// │       if i >= 0: sum += a[i--] - '0'                                    │
// │       if j >= 0: sum += b[j--] - '0'                                    │
// │       result = char(sum % 2 + '0') + result                             │
// │       carry = sum / 2                                                   │
// │                                                                         │
// │ NOTE: Build string by prepending, or reverse at end.                    │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════