/**
 * ============================================================================
 * LeetCode 99: Recover Binary Search Tree
 * https://leetcode.com/problems/recover-binary-search-tree/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * You are given the root of a BST where the values of EXACTLY two nodes 
 * have been swapped by mistake. Recover the tree without changing its structure.
 * 
 * Example:
 *       1            3
 *      / \          / \
 *     3   2   →    1   2
 *    
 *   Nodes 1 and 3 were swapped. Swap back to fix.
 * 
 * ============================================================================
 * KEY INSIGHT: FIND ANOMALIES IN INORDER TRAVERSAL
 * ============================================================================
 * 
 * Inorder of valid BST = sorted. Two swapped nodes create "inversions":
 * - If nodes are adjacent: ONE inversion (prev > curr once)
 * - If nodes are not adjacent: TWO inversions
 * 
 * Example: [1, 2, 3, 4, 5] with 2 and 4 swapped → [1, 4, 3, 2, 5]
 *   First inversion:  4 > 3  → first=4, second=3
 *   Second inversion: 3 > 2  → second=2 (update second only)
 *   Swap first(4) and second(2) to fix!
 * 
 * ============================================================================
 * APPROACHES:
 *   1. Recursive Inorder — Track prev, find inversions
 *   2. Iterative Inorder — Same with explicit stack
 *   (Follow-up: Morris Traversal for O(1) space)
 * 
 * COMPLEXITY:
 *   Time:  O(n) — full inorder traversal
 *   Space: O(h) — recursion/stack, O(1) with Morris
 * 
 * ============================================================================
 */

#include <stack>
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
// APPROACH 1: Recursive Inorder
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Do inorder traversal. When prev > curr (inversion found):
//   - First inversion: first = prev, second = curr
//   - Second inversion (if any): update second = curr only
//   After traversal, swap first->val and second->val.
// 
// WHY TWO INVERSIONS?
//   If swapped nodes are not adjacent in sorted order, the larger one 
//   creates inversion with its successor, and smaller one creates 
//   inversion with its predecessor.
// 
// TIME: O(n), SPACE: O(h) recursion stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
private:
    TreeNode* first = nullptr;
    TreeNode* second = nullptr;
    TreeNode* prev = nullptr;
    
    void inorder(TreeNode* root) {
        if (!root) return;
        
        inorder(root->left);
        
        // Check for inversion
        if (prev && root->val < prev->val) {
            if (!first) {
                // First inversion: store both nodes
                first = prev;
                second = root;
            } else {
                // Second inversion: update second only
                second = root;
            }
        }
        prev = root;
        
        inorder(root->right);
    }
    
public:
    void recoverTree(TreeNode* root) {
        inorder(root);
        swap(first->val, second->val);
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative Inorder with Stack
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Same logic as recursive, but with explicit stack for inorder.
//   Good for avoiding stack overflow on very deep trees.
// 
// TIME: O(n), SPACE: O(h) explicit stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterative {
public:
    void recoverTree(TreeNode* root) {
        stack<TreeNode*> stk;
        TreeNode* curr = root;
        TreeNode* first = nullptr;
        TreeNode* second = nullptr;
        TreeNode* prev = nullptr;
        
        while (curr || !stk.empty()) {
            // Go left
            while (curr) {
                stk.push(curr);
                curr = curr->left;
            }
            
            // Process
            curr = stk.top();
            stk.pop();
            
            // Check for inversion
            if (prev && curr->val < prev->val) {
                if (!first) {
                    first = prev;
                    second = curr;
                } else {
                    second = curr;
                }
            }
            prev = curr;
            
            // Go right
            curr = curr->right;
        }
        
        swap(first->val, second->val);
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: RECOVER BINARY SEARCH TREE
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: ADJACENT VS NON-ADJACENT SWAP                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Sorted: [1, 2, 3, 4, 5]                                                 │
// │                                                                         │
// │ Case 1: Adjacent swap (2 and 3)                                         │
// │   Result: [1, 3, 2, 4, 5]                                               │
// │   ONE inversion: 3 > 2                                                  │
// │   first=3, second=2 ← found in same inversion                           │
// │                                                                         │
// │ Case 2: Non-adjacent swap (2 and 4)                                     │
// │   Result: [1, 4, 3, 2, 5]                                               │
// │   TWO inversions: 4 > 3, then 3 > 2                                     │
// │   first=4 (from 1st), second=2 (from 2nd) ← different inversions        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Only two nodes in tree → they are the swapped pair                   │
// │ 2. Adjacent nodes swapped → only one inversion found                    │
// │ 3. Root is one of the swapped nodes                                     │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC98:  Validate Binary Search Tree (prerequisite)                       │
// │ LC94:  Binary Tree Inorder Traversal (prerequisite)                     │
// │ LC108: Convert Sorted Array to BST                                      │
// │ LC230: Kth Smallest in BST                                              │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Can you do it with O(1) space?"                                     │
// │ A: Yes! Morris Traversal — modify tree temporarily to traverse without  │
// │    stack. Restore tree structure afterward.                             │
// │                                                                         │
// │ Q: "Why update second twice?"                                           │
// │ A: For adjacent swap, there's only one inversion, so second is set in   │
// │    first inversion. For non-adjacent, second inversion gives final pair.│
// │                                                                         │
// │ Q: "What if more than two nodes are swapped?"                           │
// │ A: Would need different approach. This problem guarantees exactly two.  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ ALGORITHM:                                                              │
// │   Do inorder traversal                                                  │
// │   When prev > curr (inversion):                                         │
// │       if first is null: first = prev, second = curr                     │
// │       else: second = curr                                               │
// │   Swap first->val and second->val                                       │
// │                                                                         │
// │ MEMORY TRICK: "First inversion gives first, last inversion gives second"│
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════