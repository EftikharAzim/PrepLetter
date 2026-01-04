/**
 * ============================================================================
 * LeetCode 111: Minimum Depth of Binary Tree
 * https://leetcode.com/problems/minimum-depth-of-binary-tree/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given a binary tree, find its minimum depth.
 * Minimum depth is the number of nodes along the shortest path from the 
 * root node down to the nearest LEAF node.
 * 
 * ⚠️ CRITICAL: A leaf is a node with NO children. A node with one child
 * is NOT a leaf — this is the key difference from maximum depth!
 * 
 * Example:
 *       2
 *        \
 *         3
 *          \
 *           4
 *   
 *   Output: 3 (not 1! The path must end at a LEAF)
 * 
 * ============================================================================
 * APPROACHES COVERED:
 *   1. Recursive DFS — Handle single-child case carefully
 *   2. Iterative DFS (Stack) — Must explore all paths
 *   3. BFS (Level Order) — ⭐ OPTIMAL: stops at first leaf found
 * 
 * COMPLEXITY:
 *   Time:  O(n) worst case for all approaches
 *   Space: O(h) for DFS, O(w) for BFS where w = max width
 * 
 * ============================================================================
 * ⭐ KEY INSIGHT: BFS IS OPTIMAL FOR MINIMUM DEPTH
 * ============================================================================
 * 
 * Why? BFS processes level by level. The first leaf we encounter is 
 * guaranteed to be at minimum depth — we can return immediately!
 * DFS must explore ALL paths to find the minimum.
 * 
 * ============================================================================
 */

#include <stack>
#include <queue>
#include <algorithm>
#include <climits>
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
//   Unlike max depth, we can't just take min(left, right) because a node
//   with only one child is NOT a leaf. We must reach an actual leaf.
// 
// KEY CASES:
//   1. Null node → return 0
//   2. Leaf node (no children) → return 1
//   3. Only right child → recurse right only (left subtree doesn't have leaves)
//   4. Only left child → recurse left only
//   5. Both children → take min of both
// 
// TIME: O(n), SPACE: O(h) recursion stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
public:
    int minDepth(TreeNode* root) {
        if (!root) return 0;
        
        // Leaf node: no children
        if (!root->left && !root->right) return 1;
        
        // Only right child exists — left subtree has no leaves
        if (!root->left) return 1 + minDepth(root->right);
        
        // Only left child exists — right subtree has no leaves
        if (!root->right) return 1 + minDepth(root->left);
        
        // Both children exist — take minimum
        return 1 + min(minDepth(root->left), minDepth(root->right));
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative DFS (Stack)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Explore all paths with stack, track minimum depth among all leaves found.
//   
// NOTE: This is NOT optimal because we must explore the entire tree.
//       BFS is better for minimum depth (can stop early).
// 
// TIME: O(n), SPACE: O(h) explicit stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterativeDFS {
public:
    int minDepth(TreeNode* root) {
        if (!root) return 0;
        
        stack<pair<TreeNode*, int>> stk;  // (node, depth)
        stk.push({root, 1});
        int result = INT_MAX;
        
        while (!stk.empty()) {
            auto [node, depth] = stk.top();
            stk.pop();
            
            // Only update at leaf nodes
            if (!node->left && !node->right) {
                result = min(result, depth);
            }
            
            // Push children
            if (node->right) stk.push({node->right, depth + 1});
            if (node->left) stk.push({node->left, depth + 1});
        }
        
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 3: BFS (Level Order) — ⭐ OPTIMAL
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Process level by level. The FIRST leaf we find is at minimum depth!
//   We can return immediately — no need to explore the rest of the tree.
// 
// WHY BFS IS BETTER HERE:
//   - DFS might go deep into one subtree before finding a shallow leaf
//   - BFS guarantees the first leaf found is the shallowest
//   - For a tree with min depth 2 and max depth 1000, BFS returns after
//     visiting ~3 nodes, while DFS might visit all 1000+
// 
// TIME: O(n) worst case, but often much better
// SPACE: O(w) where w = max width
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionBFS {
public:
    int minDepth(TreeNode* root) {
        if (!root) return 0;
        
        queue<TreeNode*> q;
        q.push(root);
        int depth = 0;
        
        while (!q.empty()) {
            depth++;
            int levelSize = q.size();
            
            for (int i = 0; i < levelSize; ++i) {
                TreeNode* node = q.front();
                q.pop();
                
                // First leaf found = minimum depth!
                if (!node->left && !node->right) {
                    return depth;  // Early termination
                }
                
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }
        
        return depth;  // Should not reach here if tree is valid
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: MINIMUM DEPTH OF BINARY TREE
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⚠️ CRITICAL DIFFERENCE FROM MAXIMUM DEPTH                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Max depth: min(0, 0) = 0 works fine for missing children                │
// │ Min depth: min(0, 5) = 0 is WRONG! A missing child isn't a valid path   │
// │                                                                         │
// │ You MUST check if a node is a TRUE LEAF (both children null)            │
// │ A node with one child is NOT a leaf — you must go to its child          │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree (null root) → return 0                                    │
// │ 2. Single node → return 1 (it's a leaf!)                                │
// │ 3. Skewed tree (all left or all right) → min depth = n, not 1!          │
// │    Example: 1→2→3→4 has min depth 4, not 1                              │
// │ 4. Only one child at root → don't return 1, go to the child             │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC104: Maximum Depth of Binary Tree (simpler, no leaf check needed)     │
// │ LC110: Balanced Binary Tree                                             │
// │ LC543: Diameter of Binary Tree                                          │
// │ LC102: Binary Tree Level Order Traversal (BFS pattern)                  │
// │ LC637: Average of Levels in Binary Tree                                 │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why is BFS better than DFS for minimum depth?"                      │
// │ A: BFS finds the first leaf at the shallowest level and stops.          │
// │    DFS must explore ALL paths to find the minimum.                      │
// │                                                                         │
// │ Q: "What's wrong with return 1 + min(left, right)?"                     │
// │ A: If one child is null, its "depth" would be 0, giving wrong answer.   │
// │    Example: root with only right child would return 1 instead of going  │
// │    down the right subtree.                                              │
// │                                                                         │
// │ Q: "When is DFS better than BFS?"                                       │
// │ A: For max depth, path sum problems, or when you need to explore all    │
// │    paths anyway. DFS also uses less memory for narrow deep trees.       │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ RECURSIVE:                                                              │
// │   if (!root) return 0;                                                  │
// │   if (leaf) return 1;                                                   │
// │   if (!left) return 1 + minDepth(right);  ← KEY DIFFERENCE!             │
// │   if (!right) return 1 + minDepth(left);                                │
// │   return 1 + min(minDepth(left), minDepth(right));                      │
// │                                                                         │
// │ BFS (OPTIMAL):                                                          │
// │   Process level by level                                                │
// │   Return immediately when first leaf found                              │
// │                                                                         │
// │ MEMORY TRICK: "For min depth, BFS wins — stops at first leaf"           │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════