/**
 * ============================================================================
 * LeetCode 104: Maximum Depth of Binary Tree
 * https://leetcode.com/problems/maximum-depth-of-binary-tree/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree, return its maximum depth.
 * Maximum depth is the number of nodes along the longest path from the 
 * root node down to the farthest leaf node.
 * 
 * Example:
 *       3
 *      / \
 *     9  20
 *       /  \
 *      15   7
 *   
 *   Output: 3
 * 
 * ============================================================================
 * APPROACHES COVERED:
 *   1. Recursive DFS (Postorder) — Most intuitive
 *   2. Iterative DFS (Stack) — Avoids recursion stack overflow
 *   3. BFS (Level Order) — Count levels
 * 
 * COMPLEXITY (all approaches):
 *   Time:  O(n) — visit each node once
 *   Space: O(h) — where h = tree height (O(n) worst, O(log n) balanced)
 * 
 * ============================================================================
 */

#include <stack>
#include <queue>
#include <algorithm>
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
// APPROACH 1: Recursive DFS (Postorder)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   The depth of a tree = 1 + max(depth of left subtree, depth of right subtree)
//   This is a natural postorder pattern: compute children first, then combine.
// 
// WHY POSTORDER?
//   We need to know the depth of both subtrees BEFORE we can compute the 
//   current node's answer. Process children first, then process root.
// 
// TIME: O(n), SPACE: O(h) recursion stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
public:
    int maxDepth(TreeNode* root) {
        // Base case: empty tree has depth 0
        if (!root) return 0;
        
        // Recursively find depth of left and right subtrees
        int leftDepth = maxDepth(root->left);
        int rightDepth = maxDepth(root->right);
        
        // Current node adds 1 to the maximum of both subtrees
        return 1 + max(leftDepth, rightDepth);
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative DFS (Stack)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Simulate recursion with explicit stack. Each stack entry stores both 
//   the node AND its current depth. Track the maximum depth seen.
// 
// WHY USE THIS?
//   - Avoids potential stack overflow on very deep trees
//   - Shows interviewer you understand how recursion translates to iteration
// 
// TIME: O(n), SPACE: O(h) explicit stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterativeDFS {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        
        stack<pair<TreeNode*, int>> stk;  // (node, depth)
        stk.push({root, 1});
        int result = 0;
        
        while (!stk.empty()) {
            auto [node, depth] = stk.top();
            stk.pop();
            
            // Update max depth at each node
            result = max(result, depth);
            
            // Push children with incremented depth
            if (node->left) {
                stk.push({node->left, depth + 1});
            }
            if (node->right) {
                stk.push({node->right, depth + 1});
            }
        }
        
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 3: BFS (Level Order Traversal)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Process tree level by level. The number of levels = maximum depth.
//   Use a queue and count how many times we empty a level.
// 
// WHEN TO USE BFS VS DFS?
//   - BFS: natural for level-related problems (min depth, level order)
//   - DFS: natural for path-related problems (max depth, path sum)
//   Both work here, but BFS is slightly more intuitive for "counting levels"
// 
// TIME: O(n), SPACE: O(w) where w = max width of tree
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionBFS {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        
        queue<TreeNode*> q;
        q.push(root);
        int depth = 0;
        
        while (!q.empty()) {
            int levelSize = q.size();  // Nodes in current level
            depth++;
            
            // Process all nodes in current level
            for (int i = 0; i < levelSize; ++i) {
                TreeNode* node = q.front();
                q.pop();
                
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }
        
        return depth;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: MAXIMUM DEPTH OF BINARY TREE
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: HEIGHT VS DEPTH                                            │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ • Height of a node = longest path from that node to a leaf              │
// │ • Depth of a node = path length from root to that node                  │
// │ • Maximum depth of tree = height of root = number of levels             │
// │                                                                         │
// │ Some sources count edges, others count nodes. Clarify with interviewer! │
// │ LeetCode counts NODES (empty tree = 0, single node = 1)                 │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree (null root) → return 0                                    │
// │ 2. Single node → return 1                                               │
// │ 3. Skewed tree (all left or all right) → depth = n                      │
// │ 4. Perfect binary tree → depth = log₂(n+1)                              │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC111: Minimum Depth of Binary Tree (BFS better — finds shortest path)  │
// │ LC110: Balanced Binary Tree (uses height calculation)                   │
// │ LC543: Diameter of Binary Tree (max left + right depth)                 │
// │ LC559: Maximum Depth of N-ary Tree                                      │
// │ LC102: Binary Tree Level Order Traversal (BFS pattern)                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What about minimum depth?"                                          │
// │ A: BFS is better — stops at first leaf found. DFS must explore all.     │
// │                                                                         │
// │ Q: "How would you check if the tree is balanced?"                       │
// │ A: At each node, check |leftHeight - rightHeight| <= 1. Can optimize    │
// │    by returning -1 early if any subtree is unbalanced.                  │
// │                                                                         │
// │ Q: "What's the diameter of a tree?"                                     │
// │ A: Max of (leftHeight + rightHeight) at any node. Track during DFS.     │
// │                                                                         │
// │ Q: "Recursion vs iteration — when to use which?"                        │
// │ A: Recursion is cleaner. Iteration avoids stack overflow on deep trees. │
// │    In interviews, mention both; implement the cleaner one first.        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ RECURSIVE (3 lines):                                                    │
// │   if (!root) return 0;                                                  │
// │   return 1 + max(maxDepth(left), maxDepth(right));                      │
// │                                                                         │
// │ ITERATIVE DFS:                                                          │
// │   stack<pair<node, depth>>                                              │
// │   push(root, 1), track max depth while popping                          │
// │                                                                         │
// │ BFS:                                                                    │
// │   queue, process level by level, count levels                           │
// │                                                                         │
// │ MEMORY TRICK: "Depth = 1 + max of children"                             │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════