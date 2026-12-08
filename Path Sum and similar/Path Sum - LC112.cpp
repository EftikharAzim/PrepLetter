/**
 * ============================================================================
 * LeetCode 112: Path Sum
 * https://leetcode.com/problems/path-sum/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree and an integer targetSum, return true if 
 * the tree has a root-to-LEAF path such that adding up all values along the 
 * path equals targetSum.
 * 
 * ⚠️ CRITICAL: Path must end at a LEAF node (no children), not just any node!
 * 
 * Example:
 *         5
 *        / \
 *       4   8
 *      /   / \
 *     11  13  4
 *    /  \      \
 *   7    2      1
 *   
 *   targetSum = 22 → true (path: 5→4→11→2)
 * 
 * ============================================================================
 * KEY INSIGHT: SUBTRACT AS YOU GO
 * ============================================================================
 * 
 * Instead of tracking sum from root, SUBTRACT current node's value from target.
 * At each leaf, check if remaining target == node's value.
 * 
 * ============================================================================
 * APPROACHES:
 *   1. Recursive DFS — Most natural, subtract and check at leaves
 *   2. Iterative DFS — Stack stores (node, remainingSum) pairs
 * 
 * COMPLEXITY:
 *   Time:  O(n) — visit each node once
 *   Space: O(h) — recursion/stack depth
 * 
 * ============================================================================
 */

#include <stack>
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
// APPROACH 1: Recursive DFS
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   At each node, subtract its value from targetSum.
//   At a leaf node: check if targetSum == node->val (remaining equals this node).
//   If any path returns true, we found a valid path.
// 
// WHY CHECK AT LEAF ONLY?
//   Problem requires ROOT-TO-LEAF path. A leaf has no children.
//   Checking at non-leaf nodes would give false positives.
// 
// TIME: O(n), SPACE: O(h) recursion stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;
        
        // Leaf node: check if its value equals remaining target
        if (!root->left && !root->right) {
            return root->val == targetSum;
        }
        
        // Try both subtrees with reduced target
        return hasPathSum(root->left, targetSum - root->val) 
            || hasPathSum(root->right, targetSum - root->val);
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative DFS with Stack
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Same logic but with explicit stack.
//   Each stack entry: (node, remaining targetSum for this path).
//   At each leaf, check if remaining == node value.
// 
// NOTE: Can return early when first valid path found (optimization).
// 
// TIME: O(n), SPACE: O(h) explicit stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterative {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;
        
        stack<pair<TreeNode*, int>> stk;  // (node, remaining sum)
        stk.push({root, targetSum});
        
        while (!stk.empty()) {
            auto [node, remaining] = stk.top();
            stk.pop();
            
            // Leaf node: check if value equals remaining
            if (!node->left && !node->right) {
                if (node->val == remaining) {
                    return true;  // Early return on first match
                }
            }
            
            // Push children with updated remaining sum
            if (node->right) stk.push({node->right, remaining - node->val});
            if (node->left) stk.push({node->left, remaining - node->val});
        }
        
        return false;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: PATH SUM
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⚠️ CRITICAL: LEAF NODE CHECK                                            │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Path must end at a LEAF (no children). This is a common mistake!        │
// │                                                                         │
// │ Example:    1                                                           │
// │            /                                                            │
// │           2                                                             │
// │                                                                         │
// │ targetSum = 1 → FALSE! Node 1 is not a leaf, path must go to node 2.    │
// │ targetSum = 3 → TRUE! Path 1→2 ends at leaf.                            │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree → return false                                            │
// │ 2. Single node (root is leaf) → check if root->val == targetSum         │
// │ 3. Negative values → algorithm handles them automatically               │
// │ 4. Target = 0 → still needs a valid path to a leaf                      │
// │ 5. Node with only one child → that child is NOT optional                │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC113: Path Sum II (return all paths, not just existence)               │
// │ LC437: Path Sum III (path can start anywhere, prefix sum technique)     │
// │ LC124: Binary Tree Maximum Path Sum (hardest — any path)                │
// │ LC129: Sum Root to Leaf Numbers                                         │
// │ LC257: Binary Tree Paths (return all root-to-leaf paths as strings)     │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What if we need to return the actual path?" (LC113)                 │
// │ A: Use backtracking — add node to path, recurse, remove after.          │
// │                                                                         │
// │ Q: "What if the path doesn't have to start at root?" (LC437)            │
// │ A: Need prefix sum technique. At each node, store running sums in map.  │
// │    Check if (currentSum - target) exists in map.                        │
// │                                                                         │
// │ Q: "Can you do it with O(1) extra space?"                               │
// │ A: Morris traversal approach, but very complex for this problem.        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ ALGORITHM:                                                              │
// │   hasPathSum(node, target):                                             │
// │       if null: return false                                             │
// │       if leaf: return node->val == target                               │
// │       return hasPathSum(left, target - val)                             │
// │           || hasPathSum(right, target - val)                            │
// │                                                                         │
// │ MEMORY TRICK: "Subtract as you go, check equality at leaves"            │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════