/**
 * ============================================================================
 * LeetCode 20: Valid Parentheses
 * https://leetcode.com/problems/valid-parentheses/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given a string containing just '(', ')', '{', '}', '[', ']', determine if
 * the input string is valid. A string is valid if:
 *   • Open brackets are closed by the same type of brackets
 *   • Open brackets are closed in the correct order
 * 
 * Examples:
 *   "([)]" → false (wrong order)
 *   "{[]}" → true
 *   "()"   → true
 * 
 * ============================================================================
 * APPROACH: Stack
 * ============================================================================
 * 
 * INTUITION:
 *   - Push opening brackets onto stack
 *   - For closing brackets, check if stack top matches
 *   - At end, stack must be empty
 * 
 * TIME: O(n), SPACE: O(n)
 * 
 * ============================================================================
 */

#include <unordered_map>
#include <stack>
using namespace std;

class Solution {
public:
    bool isValid(string s) {
        unordered_map<char, char> matched {
            { ')', '(' },
            { '}', '{' },
            { ']', '[' }
        };
        stack<char> stk;
        
        for (auto& ch : s) {
            if (ch == '(' || ch == '{' || ch == '[') {
                stk.push(ch);
            }
            else if (!stk.empty() && stk.top() == matched[ch]) {
                stk.pop();
            }
            else {
                return false;
            }
        }
        return stk.empty();
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: VALID PARENTHESES
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty string → return true (no unmatched brackets)                   │
// │ 2. Only closing brackets "]]" → false (stack empty when checking)       │
// │ 3. Only opening brackets "[[" → false (stack not empty at end)          │
// │ 4. Single character → always false                                      │
// │ 5. Correct brackets but wrong order "([)]" → false                      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC22:   Generate Parentheses (backtracking)                             │
// │ LC32:   Longest Valid Parentheses (DP or stack)                         │
// │ LC301:  Remove Invalid Parentheses (BFS)                                │
// │ LC921:  Minimum Add to Make Parentheses Valid                           │
// │ LC1249: Minimum Remove to Make Valid Parentheses                        │
// │ LC844:  Backspace String Compare (similar stack pattern)                │
// │ LC1047: Remove All Adjacent Duplicates (stack pattern)                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What if there are other characters mixed in?"                       │
// │ A: Simply ignore non-bracket characters, or filter them first.          │
// │                                                                         │
// │ Q: "How would you find the longest valid substring?"                    │
// │ A: Use DP or stack storing indices. Track max distance between matches. │
// │    (LC32: Longest Valid Parentheses)                                    │
// │                                                                         │
// │ Q: "What's the minimum number of brackets to remove for validity?"      │
// │ A: Count unmatched opening and closing brackets separately.             │
// │    (LC921, LC1249)                                                      │
// │                                                                         │
// │ Q: "Can you solve without extra space?"                                 │
// │ A: For single bracket type (only parens), yes: track open count.        │
// │    For multiple types, stack is necessary.                              │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN:                                                                │
// │   stack = []                                                            │
// │   for char in string:                                                   │
// │       if opening: push to stack                                         │
// │       else if closing:                                                  │
// │           if stack empty or top doesn't match: return False             │
// │           else: pop stack                                               │
// │   return stack.empty()                                                  │
// │                                                                         │
// │ COMMON TRICK: Use map to pair closing → opening brackets                │
// │   { ')': '(', '}': '{', ']': '[' }                                      │
// │                                                                         │
// │ MEMORY TRICK: "Push open, match close, check empty at end"              │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════