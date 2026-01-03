/*
Multiply Strings - LeetCode 43

Problem Description:
Given two non-negative integers num1 and num2 represented as strings, return the product 
of num1 and num2, also represented as a string.

Note: You must not use any built-in BigInteger library or convert the inputs to integers directly.

Examples:
Example 1:
Input: num1 = "2", num2 = "3"
Output: "6"

Example 2:
Input: num1 = "123", num2 = "456"
Output: "56088"
Explanation: 123 × 456 = 56088

Example 3:
Input: num1 = "0", num2 = "0"
Output: "0"
/**
 * ============================================================================
 * LeetCode 43: Multiply Strings
 * https://leetcode.com/problems/multiply-strings/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given two non-negative integers represented as strings, return the product
 * of the two numbers, also represented as a string.
 * 
 * You cannot use any built-in BigInteger library or convert inputs to integers.
 * 
 * Examples:
 *   "2" × "3" = "6"
 *   "123" × "456" = "56088"
 * 
 * ============================================================================
 * APPROACH: Grade School Multiplication
 * ============================================================================
 * 
 * KEY INSIGHT: Position Mapping
 *   When multiplying num1[i] by num2[j]:
 *   - The result contributes to positions (i + j) and (i + j + 1)
 *   - Position (i + j + 1) gets the ones digit
 *   - Position (i + j) gets the carry (tens digit)
 * 
 * Example: 123 × 456
 *       1  2  3    (indices 0, 1, 2)
 *     × 4  5  6    (indices 0, 1, 2)
 *     ---------
 *     Result array of length m + n
 * 
 * TIME: O(m × n), SPACE: O(m + n)
 * 
 * ============================================================================
 */

#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    string multiply(string num1, string num2) {
        int m = num1.size();
        int n = num2.size();
        
        // Result can have at most m + n digits
        vector<int> result(m + n, 0);
        
        // Multiply each digit from right to left
        for (int i = m - 1; i >= 0; --i) {
            for (int j = n - 1; j >= 0; --j) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                int p1 = i + j;      // Carry position
                int p2 = i + j + 1;  // Current digit position
                
                int sum = mul + result[p2];
                
                result[p2] = sum % 10;
                result[p1] += sum / 10;
            }
        }
        
        // Convert result array to string, skipping leading zeros
        string str = "";
        for (int num : result) {
            if (!(str.empty() && num == 0)) {
                str += to_string(num);
            }
        }
        
        return str.empty() ? "0" : str;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: MULTIPLY STRINGS
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: POSITION MAPPING FORMULA                                   │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │     i = 0  1  2         Example: 123 × 45                               │
// │         1  2  3                                                         │
// │     ×   4  5            j = 0  1                                        │
// │     ───────────                                                         │
// │         5 10 15   ← 3×5, 2×5, 1×5 contribute to positions j+i+1         │
// │      4  8 12      ← 3×4, 2×4, 1×4 contribute to positions j+i+1         │
// │                                                                         │
// │ num1[i] × num2[j] contributes to result[i+j+1] (ones) and result[i+j]   │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Either input is "0" → result is "0"                                  │
// │ 2. Leading zeros in result → must skip them                             │
// │ 3. Single digit multiplication                                          │
// │ 4. Very large numbers (the whole point of this problem!)                │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC66:  Plus One                                                         │
// │ LC67:  Add Binary                                                       │
// │ LC415: Add Strings                                                       │
// │ LC2:   Add Two Numbers                                                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Can you do better than O(m × n)?"                                   │
// │ A: Yes! Karatsuba algorithm achieves O(n^1.585). Even faster algorithms │
// │    exist (Toom-Cook, FFT-based) but are complex for interviews.         │
// │                                                                         │
// │ Q: "Why not convert to int and multiply?"                               │
// │ A: Numbers can be arbitrarily large (thousands of digits), exceeding    │
// │    int, long, or even long long capacity.                               │
// │                                                                         │
// │ Q: "Explain the position formula i + j + 1"                             │
// │ A: If num1 has m digits and num2 has n digits, result has at most m+n   │
// │    digits. Digit at index i from num1 and j from num2 (0-indexed from   │
// │    left) represents values 10^(m-1-i) and 10^(n-1-j). Product goes to   │
// │    position (m-1-i)+(n-1-j) from right, which is i+j+1 from left.       │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN:                                                                │
// │   result = array of size (m + n), all zeros                             │
// │   for i from m-1 to 0:                                                  │
// │       for j from n-1 to 0:                                              │
// │           mul = digit1 × digit2                                         │
// │           p1, p2 = i+j, i+j+1                                           │
// │           sum = mul + result[p2]                                        │
// │           result[p2] = sum % 10                                         │
// │           result[p1] += sum / 10                                        │
// │   skip leading zeros, return as string                                  │
// │                                                                         │
// │ MEMORY TRICK: "Multiply at i,j → store at i+j and i+j+1"                │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════