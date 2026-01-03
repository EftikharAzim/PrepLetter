/*
Backspace String Compare - LeetCode 844

Problem Description:
Given two strings s and t, return true if they are equal when both are typed into empty text editors. 
'#' means a backspace character.

Note that after backspacing an empty text, the text will continue empty.

Examples:
Example 1:
Input: s = "ab#c", t = "ad#c"
Output: true
Explanation: Both s and t become "ac".

Example 2:
Input: s = "ab##", t = "#a#c"
Output: true
Explanation: Both s and t become "".

Example 3:
Input: s = "a##c", t = "#a#c"
Output: true
Explanation: Both s and t become "c".

Example 4:
Input: s = "a#c", t = "b"
Output: false
Explanation: s becomes "c" while t becomes "b".

Constraints:
• 1 <= s.length, t.length <= 200
• s and t only contain lowercase letters and '#' characters.

============================================================================
APPROACH 1: Stack Simulation
============================================================================

TIME: O(n + m), SPACE: O(n + m)

============================================================================
*/

#include <stack>
using namespace std;

class Solution {
public:
    bool backspaceCompare(string s, string t) {
        stack<char> stk1, stk2;
        
        for (int i = 0; i < (int)s.size(); ++i) {
            if (s[i] == '#' && !stk1.empty()) {
                stk1.pop();
            }
            else if (s[i] != '#') {
                stk1.push(s[i]);
            }
        }

        for (int i = 0; i < (int)t.size(); ++i) {
            if (t[i] == '#' && !stk2.empty()) {
                stk2.pop();
            }
            else if (t[i] != '#') {
                stk2.push(t[i]);
            }
        }
        
        return stk1 == stk2;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: BACKSPACE STRING COMPARE
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Backspace on empty string → stays empty, no error                    │
// │ 2. More backspaces than characters → final string is empty              │
// │ 3. No backspaces → compare strings directly                             │
// │ 4. All backspaces → both become empty                                   │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC20:   Valid Parentheses (same stack pattern)                          │
// │ LC1047: Remove All Adjacent Duplicates (similar stack pattern)          │
// │ LC71:   Simplify Path (stack for path navigation)                       │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⭐ IMPORTANT: O(1) SPACE FOLLOW-UP                                      │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Interviewer will likely ask: "Can you solve with O(1) space?"           │
// │                                                                         │
// │ YES! Use two-pointer approach from RIGHT TO LEFT:                       │
// │   1. Start from end of both strings                                     │
// │   2. Count backspaces, skip cancelled characters                        │
// │   3. Compare remaining characters                                       │
// │                                                                         │
// │ See Backspace String Compare - Alternatives.cpp for implementation      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why process from right to left for O(1) space?"                     │
// │ A: Backspace affects PREVIOUS character. Going right-to-left lets us    │
// │    count backspaces before seeing the characters they cancel.           │
// │                                                                         │
// │ Q: "What's the trade-off between approaches?"                           │
// │ A: Stack: O(n+m) space but simpler. Two-pointer: O(1) space but more    │
// │    complex logic.                                                       │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ STACK APPROACH:                                                         │
// │   for each char:                                                        │
// │       if '#' and stack not empty: pop                                   │
// │       elif not '#': push                                                │
// │   compare final stacks                                                  │
// │                                                                         │
// │ O(1) SPACE (two-pointer from right):                                    │
// │   while i >= 0 or j >= 0:                                               │
// │       i = findNextValidChar(s, i)  # skip cancelled chars               │
// │       j = findNextValidChar(t, j)                                       │
// │       if chars don't match: return False                                │
// │       i--, j--                                                          │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════