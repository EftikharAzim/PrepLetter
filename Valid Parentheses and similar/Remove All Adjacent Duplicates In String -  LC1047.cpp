/*
Remove All Adjacent Duplicates In String - LeetCode 1047

Problem Description:
You are given a string s consisting of lowercase English letters. A duplicate removal consists of 
choosing two adjacent and equal characters and removing them.

We repeatedly make duplicate removals on s until we no longer can.

Return the final string after all such duplicate removals have been made. 
It can be proven that the answer is unique.

Examples:
Example 1:
Input: s = "abbaca"
Output: "ca"
Explanation: 
For example, in "abbaca" we could remove "bb" since the letters are adjacent and equal,
and this is the only possible move. The result of this move is that the string becomes "aaca",
of which only "aa" is possible, so the final string is "ca".

Example 2:
Input: s = "azxxzy"
Output: "ay"
Explanation: 
Remove "xx" → "azzy"
Remove "zz" → "ay"

Constraints:
• 1 <= s.length <= 10^5
• s consists of lowercase English letters only.

============================================================================
APPROACH: Stack-like String Building
============================================================================

INTUITION:
  - Use result string as a stack
  - If current char matches top of "stack": remove (duplicate found)
  - Otherwise: add current char

This is essentially the same pattern as Valid Parentheses, but matching
identical adjacent characters instead of bracket pairs!

TIME: O(n), SPACE: O(n)

============================================================================
*/

#include <string>
using namespace std;

class Solution {
public:
    string removeDuplicates(string s) {
        string res;
        
        for (int i = 0; i < (int)s.size(); ++i) {
            if (!res.empty() && res.back() == s[i]) {
                res.pop_back();
            } else {
                res.push_back(s[i]);
            }
        }
        
        return res;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: REMOVE ALL ADJACENT DUPLICATES
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: SAME PATTERN AS VALID PARENTHESES                          │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Valid Parentheses: match opening/closing brackets                       │
// │ Remove Duplicates: match identical adjacent characters                  │
// │                                                                         │
// │ Both use stack pattern: push, check top, pop if match                   │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty string → return empty                                          │
// │ 2. No duplicates → return original string                               │
// │ 3. All characters pair up → return empty ("aabb" → "")                  │
// │ 4. Chain reaction ("abba" → "aa" → "")                                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC20:   Valid Parentheses (same stack pattern!)                         │
// │ LC844:  Backspace String Compare (similar stack pattern)                │
// │ LC1209: Remove All Adjacent Duplicates in String II (k duplicates)      │
// │ LC316:  Remove Duplicate Letters (different! uses greedy stack)         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What about removing k adjacent duplicates?" (LC1209)                │
// │ A: Track count with each character on stack. Pop when count reaches k.  │
// │    Use stack<pair<char, int>> to store (character, count).              │
// │                                                                         │
// │ Q: "Why use string instead of explicit stack?"                          │
// │ A: string has push_back/pop_back → acts as stack. Avoids reversing.     │
// │    Also more cache-friendly than std::stack.                            │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN (use string as stack):                                          │
// │   result = ""                                                           │
// │   for char in s:                                                        │
// │       if result not empty AND result[-1] == char:                       │
// │           result.pop_back()  ← duplicate pair found                     │
// │       else:                                                             │
// │           result.push_back(char)                                        │
// │   return result                                                         │
// │                                                                         │
// │ MEMORY TRICK: "Same as Valid Parentheses, but matching same chars"      │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════