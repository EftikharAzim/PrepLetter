/*
Longest Substring Without Repeating Characters - LeetCode 3

Problem Description:
Given a string s, find the length of the longest substring without repeating characters.

Examples:
Example 1:
Input: s = "abcabcbb"
Output: 3
Explanation: The answer is "abc", with the length of 3.

Example 2:
Input: s = "bbbbb"
Output: 1
Explanation: The answer is "b", with the length of 1.

Example 3:
Input: s = "pwwkew"
Output: 3
Explanation: The answer is "wke", with the length of 3.
Notice that the answer must be a substring, "pwke" is a subsequence and not a substring.

Example 4:
Input: s = ""
Output: 0

Constraints:
• 0 <= s.length <= 5 * 10^4
• s consists of English letters, digits, symbols and spaces.

============================================================================
APPROACH: Sliding Window with HashMap
============================================================================

INTUITION:
  - Use two pointers (left, right) to maintain a sliding window
  - HashMap stores the most recent index of each character
  - When duplicate found: move left pointer to skip past the duplicate
  - Track maximum window size seen so far

KEY INSIGHT: When we find a duplicate character, we don't need to move
the left pointer one by one. We can jump directly to the position
after the previous occurrence.

TIME: O(n), SPACE: O(min(m, n)) where m is the character set size

============================================================================
*/

#include <unordered_map>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_map<char, int> charIndex;
        int left = 0;
        int right = 0;
        int n = s.size();
        int maxLength = 0;
        
        while (right < n) {
            char currentChar = s[right];
            
            // If character seen before AND within current window
            if (charIndex.count(currentChar) && charIndex[currentChar] >= left) {
                // Move left pointer past the duplicate
                left = charIndex[currentChar] + 1;
            }
            
            // Update most recent index of current character
            charIndex[currentChar] = right;
            
            // Update maximum length
            maxLength = max(maxLength, right - left + 1);
            
            right++;
        }
        
        return maxLength;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⭐ KEY INSIGHT: THE SLIDING WINDOW PATTERN                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ This is THE classic sliding window problem. Master this and you can    │
// │ solve most sliding window variations!                                   │
// │                                                                         │
// │ Pattern:                                                                │
// │   1. Expand window by moving right pointer                              │
// │   2. When constraint violated → shrink window from left                 │
// │   3. Track the answer (max/min window size)                             │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty string → return 0                                              │
// │ 2. All same characters "aaaa" → return 1                                │
// │ 3. All unique characters "abcd" → return length of string               │
// │ 4. Single character "a" → return 1                                      │
// │ 5. Spaces and special characters → same logic applies                   │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC76:  Minimum Window Substring (hard sliding window)                   │
// │ LC438: Find All Anagrams in a String                                    │
// │ LC567: Permutation in String                                            │
// │ LC424: Longest Repeating Character Replacement                          │
// │ LC159: Longest Substring with At Most Two Distinct Chars (premium)      │
// │ LC340: Longest Substring with At Most K Distinct Chars (premium)        │
// │ LC1004: Max Consecutive Ones III                                        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What if we need to allow at most K repeating characters?"           │
// │ A: Modify condition: shrink window when count[char] > K.                │
// │                                                                         │
// │ Q: "What if we need to return the substring, not just length?"          │
// │ A: Track start index when updating maxLength. Return s.substr(start,len)│
// │                                                                         │
// │ Q: "Can you do this with O(1) space?"                                   │
// │ A: Yes! If charset is ASCII, use int[128] array instead of HashMap.     │
// │    Store index+1 (0 means unseen). This gives constant space.           │
// │                                                                         │
// │ Q: "Why check charIndex[currentChar] >= left?"                          │
// │ A: Old index might be from before current window. We only care about    │
// │    duplicates within our current window.                                │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ OPTIMIZATION: ARRAY-BASED APPROACH                                      │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ int lengthOfLongestSubstring(string s) {                                │
// │     int last[128];  // ASCII characters                                 │
// │     memset(last, -1, sizeof(last));                                     │
// │     int left = 0, maxLen = 0;                                           │
// │                                                                         │
// │     for (int right = 0; right < s.size(); right++) {                    │
// │         if (last[s[right]] >= left)                                     │
// │             left = last[s[right]] + 1;                                  │
// │         last[s[right]] = right;                                         │
// │         maxLen = max(maxLen, right - left + 1);                         │
// │     }                                                                   │
// │     return maxLen;                                                      │
// │ }                                                                       │
// │                                                                         │
// │ This is faster due to O(1) array access vs HashMap overhead.            │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PATTERN:                                                                │
// │   map = {}  // char → last index                                        │
// │   left = 0, maxLen = 0                                                  │
// │   for right in range(len(s)):                                           │
// │       if s[right] in map AND map[s[right]] >= left:                     │
// │           left = map[s[right]] + 1  ← jump past duplicate               │
// │       map[s[right]] = right                                             │
// │       maxLen = max(maxLen, right - left + 1)                            │
// │                                                                         │
// │ MEMORY TRICKS:                                                          │
// │   • "Expand right, shrink left when duplicate"                          │
// │   • "Store index, not just seen flag"                                   │
// │   • "Check if duplicate is within current window"                       │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════