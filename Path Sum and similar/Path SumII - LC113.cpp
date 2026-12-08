/**
 * ============================================================================
 * LeetCode 113: Path Sum II
 * https://leetcode.com/problems/path-sum-ii/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree and an integer targetSum, return all 
 * root-to-leaf paths where the sum of node values equals targetSum.
 * 
 * Example:
 *         5
 *        / \
 *       4   8
 *      /   / \
 *     11  13  4
 *    /  \    / \
 *   7    2  5   1
 *   
 *   targetSum = 22 → [[5,4,11,2], [5,8,4,5]]
 * 
 * ============================================================================
 * KEY INSIGHT: BACKTRACKING
 * ============================================================================
 * 
 * This is Path Sum I + "collect the path". Use backtracking:
 *   1. Add current node to path
 *   2. At leaf: if sum matches, save a copy of path
 *   3. Recurse to children
 *   4. Remove current node from path (backtrack)
 * 
 * ============================================================================
 * COMPLEXITY:
 *   Time:  O(n²) worst case — O(n) nodes, each path can be O(n) length
 *   Space: O(n) — recursion depth + path storage
 * 
 * ============================================================================
 */

#include <vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH: DFS with Backtracking
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   1. Add node to current path
//   2. If leaf and sum matches: save path to results
//   3. Recurse left and right with (targetSum - node->val)
//   4. Backtrack: remove node from path before returning
// 
// WHY BACKTRACKING?
//   We reuse the same path vector for all branches. After exploring a 
//   subtree, we must undo our choice (pop_back) before exploring siblings.
// 
// NOTE ON COPYING:
//   When we find a valid path, we push a COPY to results. The path vector
//   itself will be modified as we backtrack.
// 
// TIME: O(n²), SPACE: O(n)
// 
// ═══════════════════════════════════════════════════════════════════════════

class Solution {
private:
    void dfs(TreeNode* root, int targetSum, vector<int>& path, vector<vector<int>>& result) {
        if (!root) return;
        
        // 1. Choose: add current node to path
        path.push_back(root->val);
        
        // 2. Check: if leaf and sum matches, save path
        if (!root->left && !root->right) {
            if (root->val == targetSum) {
                result.push_back(path);  // Copy path to results
            }
        }
        
        // 3. Explore: recurse to children
        dfs(root->left, targetSum - root->val, path, result);
        dfs(root->right, targetSum - root->val, path, result);
        
        // 4. Unchoose: backtrack
        path.pop_back();
    }
    
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> result;
        vector<int> path;
        dfs(root, targetSum, path, result);
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: PATH SUM II
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: THE BACKTRACKING TEMPLATE                                  │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ This problem demonstrates the classic backtracking pattern:             │
// │                                                                         │
// │   void backtrack(state):                                                │
// │       if goal_reached:                                                  │
// │           save_result(state)                                            │
// │           return                                                        │
// │                                                                         │
// │       for each choice:                                                  │
// │           make_choice()          ← add to path                          │
// │           backtrack(new_state)   ← recurse                              │
// │           undo_choice()          ← remove from path                     │
// │                                                                         │
// │ This pattern is reusable for: subsets, permutations, combinations.      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree → return empty result []                                  │
// │ 2. No valid paths → return empty result []                              │
// │ 3. Multiple valid paths → return all of them                            │
// │ 4. Single node tree → check if node value equals targetSum              │
// │ 5. Negative values → handled automatically by subtraction               │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC112: Path Sum (just check existence, simpler)                         │
// │ LC437: Path Sum III (any start point, prefix sum)                       │
// │ LC257: Binary Tree Paths (return all paths as strings)                  │
// │ LC78:  Subsets (same backtracking pattern)                              │
// │ LC46:  Permutations (same backtracking pattern)                         │
// │ LC39:  Combination Sum (same backtracking pattern)                      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why do we need to copy the path when saving?"                       │
// │ A: The path vector is shared and will be modified during backtracking.  │
// │    Without copying, saved paths would be corrupted.                     │
// │                                                                         │
// │ Q: "Can you do it iteratively?"                                         │
// │ A: Yes, but complex. Stack would need to store (node, path, remaining). │
// │    Recursive is cleaner and preferred in interviews.                    │
// │                                                                         │
// │ Q: "What's the time complexity?"                                        │
// │ A: O(n²) worst case. We visit n nodes, and copying each path can be O(n)│
// │    In a balanced tree, paths are O(log n), so closer to O(n log n).     │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ ALGORITHM:                                                              │
// │   dfs(node, target, path, result):                                      │
// │       if null: return                                                   │
// │       path.push_back(node->val)        ← CHOOSE                         │
// │       if leaf && val == target:                                         │
// │           result.push_back(path)       ← SAVE (copy!)                   │
// │       dfs(left, target - val)          ← EXPLORE                        │
// │       dfs(right, target - val)                                          │
// │       path.pop_back()                  ← UNCHOOSE (backtrack)           │
// │                                                                         │
// │ MEMORY TRICK: "Push → Check → Recurse → Pop"                            │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════