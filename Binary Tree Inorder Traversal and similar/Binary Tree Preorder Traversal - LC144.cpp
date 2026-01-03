/**
 * ============================================================================
 * LeetCode 144: Binary Tree Preorder Traversal
 * https://leetcode.com/problems/binary-tree-preorder-traversal/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree, return the preorder traversal of its 
 * nodes' values.
 * 
 * Example:
 *   Input:  root = [1, null, 2, 3]
 *   Output: [1, 2, 3]
 * 
 * ============================================================================
 * PREORDER DEFINITION: Root → Left → Right
 * ============================================================================
 * 
 * COMPLEXITY ANALYSIS (both approaches):
 *   Time:  O(n)  — visit each node exactly once
 *   Space: O(h)  — recursion stack / explicit stack, where h = tree height
 *                  Worst case O(n) for skewed tree, O(log n) for balanced
 * 
 * ============================================================================
 * KEY INSIGHT FOR ITERATIVE APPROACH:
 *   Push RIGHT child first, then LEFT. Stack is LIFO, so LEFT pops first.
 *   This mirrors the implicit call stack order in recursion.
 * 
 * ============================================================================
 * INTERVIEW TALKING POINTS:
 *   1. Recursive is intuitive but uses implicit call stack
 *   2. Iterative avoids potential stack overflow on very deep trees
 *   3. Morris Traversal exists for O(1) space (temporarily modifies tree)
 *   4. Preorder is useful for: copying trees, prefix expressions, 
 *      serialization
 * 
 * ============================================================================
 * COMPARISON WITH OTHER TRAVERSALS:
 * 
 * | Traversal  | Order       | Recursive Pattern         | Stack Push Order  |
 * |------------|-------------|---------------------------|-------------------|
 * | Preorder   | Root→L→R    | process, left, right      | right, left       |
 * | Inorder    | L→Root→R    | left, process, right      | (different logic) |
 * | Postorder  | L→R→Root    | left, right, process      | (two stacks/flag) |
 * 
 * ============================================================================
 */

#include <vector>
#include <stack>
using namespace std;

/**
 * Definition for a binary tree node.
 */
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 1: Recursive Solution
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Preorder means we visit the root first, then recursively traverse the 
//   left subtree, and finally the right subtree. The recursive call stack 
//   naturally handles the order for us.
// 
// PATTERN TO MEMORIZE:
//   if (!root) return;
//   process(root);      ← root first (PRE-order)
//   recurse(left);
//   recurse(right);
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
private:
    void preorder(TreeNode* root, vector<int>& result) {
        if (!root) return;               // Base case: null node
        
        result.push_back(root->val);     // 1. Process root (PRE-order)
        preorder(root->left, result);    // 2. Traverse left subtree
        preorder(root->right, result);   // 3. Traverse right subtree
    }
    
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> result;
        preorder(root, result);
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative Solution (Explicit Stack)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   We simulate the recursive call stack with an explicit stack. Since we 
//   want to process LEFT before RIGHT but stack is LIFO (Last-In-First-Out),
//   we push RIGHT child first, then LEFT child. When we pop, LEFT comes out
//   first — exactly what we need.
// 
// WHY THIS MATTERS:
//   - Avoids potential stack overflow on deep trees
//   - More control over the traversal process
//   - Foundation for more complex iterative tree algorithms
// 
// PATTERN TO MEMORIZE:
//   push(root)
//   while (!empty):
//       node = pop()
//       process(node)
//       push(right)   ← RIGHT first (will be processed last)
//       push(left)    ← LEFT second (will be processed first due to LIFO)
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterative {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> result;
        if (!root) return result;
        
        stack<TreeNode*> st;
        st.push(root);
        
        while (!st.empty()) {
            TreeNode* node = st.top();
            st.pop();
            
            result.push_back(node->val);  // Process current node
            
            // Push RIGHT first so LEFT is processed first (LIFO property)
            if (node->right) st.push(node->right);
            if (node->left) st.push(node->left);
        }
        
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: PREORDER TRAVERSAL
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree (root == null) → return empty vector                      │
// │ 2. Single node → return [root.val]                                      │
// │ 3. Skewed tree (all left or all right) → degenerates to linked list     │
// │    - Space becomes O(n) for right-skewed, O(1) for left-skewed          │
// │ 4. Complete/Perfect binary tree → balanced case, O(log n) space         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC94:  Binary Tree Inorder Traversal                                    │
// │ LC145: Binary Tree Postorder Traversal                                  │
// │ LC102: Binary Tree Level Order Traversal (BFS comparison)               │
// │ LC589: N-ary Tree Preorder Traversal                                    │
// │ LC114: Flatten Binary Tree to Linked List (uses preorder)               │
// │ LC297: Serialize/Deserialize Binary Tree (preorder serialization)       │
// │ LC105: Construct Tree from Preorder and Inorder                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Can you do this without recursion?"                                 │
// │ A: Yes, use explicit stack. Push right first, then left.                │
// │                                                                         │
// │ Q: "Can you do this with O(1) space?"                                   │
// │ A: Yes, Morris Traversal uses threaded binary tree (modifies tree).     │
// │                                                                         │
// │ Q: "What's preorder useful for?"                                        │
// │ A: Copying trees, serialization, creating prefix expressions.           │
// │                                                                         │
// │ Q: "How would you modify this for N-ary tree?"                          │
// │ A: Push children in reverse order (rightmost first).                    │
// │                                                                         │
// │ Q: "Given preorder and inorder, reconstruct the tree?"                  │
// │ A: First element of preorder is root. Find it in inorder to split       │
// │    left/right subtrees. Recurse. (LC105)                                │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ PREORDER = Root → Left → Right                                          │
// │                                                                         │
// │ RECURSIVE:           ITERATIVE:                                         │
// │   process(root)        push(root)                                       │
// │   recurse(left)        while !empty:                                    │
// │   recurse(right)         pop → process                                  │
// │                          push(RIGHT)  ← first                           │
// │                          push(LEFT)   ← second                          │
// │                                                                         │
// │ TIME: O(n)  |  SPACE: O(h), worst O(n), best O(log n)                   │
// │                                                                         │
// │ MEMORY TRICK: "Push Right Before Left" (PRBL)                           │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════