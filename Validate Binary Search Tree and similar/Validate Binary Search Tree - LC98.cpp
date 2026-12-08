/**
 * ============================================================================
 * LeetCode 98: Validate Binary Search Tree
 * https://leetcode.com/problems/validate-binary-search-tree/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree, determine if it is a valid BST.
 * 
 * A valid BST:
 *   - Left subtree contains only nodes with keys LESS THAN the node's key
 *   - Right subtree contains only nodes with keys GREATER THAN the node's key
 *   - Both left and right subtrees must also be valid BSTs
 * 
 * ⚠️ CRITICAL: It's not just about immediate children! The ENTIRE left 
 * subtree must be less than root, not just the left child.
 * 
 * Example of INVALID BST:
 *       5
 *      / \
 *     1   4
 *        / \
 *       3   6
 *   3 is less than 5 but appears in right subtree — INVALID!
 * 
 * ============================================================================
 * KEY INSIGHT: INORDER TRAVERSAL OF BST = SORTED ORDER
 * ============================================================================
 * 
 * A BST's inorder traversal produces values in strictly increasing order.
 * So we can validate by checking: each value > previous value in inorder.
 * 
 * ============================================================================
 * APPROACHES:
 *   1. Recursive Inorder — Track previous value, check strictly increasing
 *   2. Iterative Inorder — Same logic with explicit stack
 *   (Alternative: min/max range approach — pass valid range to each node)
 * 
 * COMPLEXITY:
 *   Time:  O(n) — visit each node once
 *   Space: O(h) — stack depth (O(n) worst, O(log n) balanced)
 * 
 * ============================================================================
 */

#include <stack>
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
// APPROACH 1: Recursive Inorder
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Do inorder traversal. At each node, check if value > previous value.
//   If any value is <= previous, it's not a valid BST.
// 
// WHY LONG FOR PREV?
//   Node values can be INT_MIN. Using (long)INT_MIN - 1 ensures we can 
//   handle the first node correctly even if its value is INT_MIN.
// 
// TIME: O(n), SPACE: O(h) recursion stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
private:
    long prev = (long)INT_MIN - 1;  // Handles INT_MIN edge case
    
public:
    bool isValidBST(TreeNode* root) {
        if (!root) return true;
        
        // Check left subtree
        if (!isValidBST(root->left)) return false;
        
        // Check current node: must be greater than previous
        if (root->val <= prev) return false;
        prev = root->val;
        
        // Check right subtree
        if (!isValidBST(root->right)) return false;
        
        return true;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative Inorder with Stack
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Same as recursive but with explicit stack for inorder traversal.
//   Pattern: go left as far as possible, process, then go right.
// 
// ITERATIVE INORDER PATTERN:
//   while (curr || !stack.empty()) {
//       while (curr) { push(curr); curr = curr->left; }  // Go left
//       curr = pop(); process(curr);                      // Process
//       curr = curr->right;                               // Go right
//   }
// 
// TIME: O(n), SPACE: O(h) explicit stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterative {
public:
    bool isValidBST(TreeNode* root) {
        stack<TreeNode*> stk;
        TreeNode* curr = root;
        long prev = (long)INT_MIN - 1;
        
        while (curr || !stk.empty()) {
            // Go as far left as possible
            while (curr) {
                stk.push(curr);
                curr = curr->left;
            }
            
            // Process current node
            curr = stk.top();
            stk.pop();
            
            // Validate: current must be greater than previous
            if (curr->val <= prev) {
                return false;
            }
            prev = curr->val;
            
            // Go right
            curr = curr->right;
        }
        
        return true;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: VALIDATE BINARY SEARCH TREE
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⚠️ CRITICAL: THE COMMON MISTAKE                                         │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ WRONG approach: Just check node->left < node && node->right > node      │
// │                                                                         │
// │ This fails for:    5                                                    │
// │                   / \                                                   │
// │                  1   6                                                  │
// │                     / \                                                 │
// │                    3   7     ← 3 < 5 but is in right subtree!           │
// │                                                                         │
// │ The ENTIRE left subtree must be < root, not just immediate child.       │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree → return true                                             │
// │ 2. Single node → return true                                            │
// │ 3. Duplicate values → NOT a valid BST (must be strictly less/greater)   │
// │ 4. INT_MIN / INT_MAX as node values → use long for prev                 │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ALTERNATIVE: MIN/MAX RANGE APPROACH                                     │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Pass valid range [min, max] to each node.                               │
// │ For left child: range becomes [min, node->val)                          │
// │ For right child: range becomes (node->val, max]                         │
// │                                                                         │
// │ bool isValid(node, min, max):                                           │
// │     if (!node) return true;                                             │
// │     if (node->val <= min || node->val >= max) return false;             │
// │     return isValid(left, min, node->val)                                │
// │         && isValid(right, node->val, max);                              │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC99:  Recover Binary Search Tree (find and fix swapped nodes)          │
// │ LC108: Convert Sorted Array to BST                                      │
// │ LC230: Kth Smallest Element in BST (inorder traversal)                  │
// │ LC94:  Binary Tree Inorder Traversal (prerequisite)                     │
// │ LC700: Search in BST                                                    │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What if we allow duplicate values?"                                 │
// │ A: Change condition to < instead of <=. But careful: duplicates go      │
// │    left or right? Clarify with interviewer.                             │
// │                                                                         │
// │ Q: "Can you do it without extra space for prev?"                        │
// │ A: Use min/max range approach with recursion parameters.                │
// │                                                                         │
// │ Q: "What's the relationship between BST and inorder?"                   │
// │ A: Inorder traversal of BST = sorted order. This is fundamental!        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ KEY INSIGHT: Inorder(BST) = sorted → check strictly increasing          │
// │                                                                         │
// │ RECURSIVE:                                                              │
// │   if (!root) return true;                                               │
// │   if (!isValid(left)) return false;                                     │
// │   if (root->val <= prev) return false;                                  │
// │   prev = root->val;                                                     │
// │   return isValid(right);                                                │
// │                                                                         │
// │ ITERATIVE INORDER:                                                      │
// │   while (curr || !stack.empty()):                                       │
// │       go left, push all                                                 │
// │       pop, check > prev, update prev                                    │
// │       go right                                                          │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════