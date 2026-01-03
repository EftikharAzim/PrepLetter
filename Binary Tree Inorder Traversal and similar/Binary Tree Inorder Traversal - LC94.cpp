/**
 * ============================================================================
 * LeetCode 94: Binary Tree Inorder Traversal
 * https://leetcode.com/problems/binary-tree-inorder-traversal/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree, return the inorder traversal of its 
 * nodes' values.
 * 
 * Example:
 *   Input:  root = [1, null, 2, 3]
 *   Output: [1, 3, 2]
 * 
 * ============================================================================
 * INORDER DEFINITION: Left → Root → Right
 * ============================================================================
 * 
 * WHY INORDER MATTERS:
 *   - For BST: inorder gives nodes in SORTED order (critical interview fact!)
 *   - Useful for: expression trees, BST validation, finding kth smallest
 * 
 * COMPLEXITY ANALYSIS (both approaches):
 *   Time:  O(n)  — visit each node exactly once
 *   Space: O(h)  — recursion stack / explicit stack, where h = tree height
 *                  Worst case O(n) for skewed tree, O(log n) for balanced
 * 
 * ============================================================================
 * KEY INSIGHT FOR ITERATIVE APPROACH:
 *   Unlike preorder, we can't just pop and process. We must go as far LEFT
 *   as possible first, THEN process, THEN go right. The pattern is:
 *   "Go left until null, then backtrack: process current, then go right"
 * 
 * ============================================================================
 * INTERVIEW TALKING POINTS:
 *   1. Inorder on BST = sorted output (O(n) to get sorted array)
 *   2. Iterative inorder is trickier than preorder — be ready to explain why
 *   3. Morris Inorder Traversal achieves O(1) space using threaded trees
 *   4. This pattern is foundation for: BST iterator, kth smallest in BST
 * 
 * ============================================================================
 * COMPARISON WITH OTHER TRAVERSALS:
 * 
 * | Traversal  | Order       | When to process  | Iterative complexity |
 * |------------|-------------|------------------|----------------------|
 * | Preorder   | Root→L→R    | Before children  | Simple (pop & push)  |
 * | Inorder    | L→Root→R    | Between children | Medium (go-left loop)|
 * | Postorder  | L→R→Root    | After children   | Hard (need 2 stacks) |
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
//   Inorder means we first explore the entire left subtree, then visit the 
//   root, then explore the right subtree. The recursive call stack naturally
//   defers processing the root until the left subtree is fully explored.
// 
// PATTERN TO MEMORIZE:
//   if (!root) return;
//   recurse(left);
//   process(root);      ← root in the middle (IN-order)
//   recurse(right);
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
private:
    void inorder(TreeNode* root, vector<int>& result) {
        if (!root) return;               // Base case: null node
        
        inorder(root->left, result);     // 1. Traverse left subtree first
        result.push_back(root->val);     // 2. Process root (IN-order)
        inorder(root->right, result);    // 3. Traverse right subtree
    }
    
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> result;
        inorder(root, result);
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative Solution (Explicit Stack)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   We need to go as far LEFT as possible, pushing nodes onto the stack.
//   When we hit null, we backtrack (pop), process that node, then go RIGHT.
//   
//   Think of it as: "Drill left, backtrack to process, then go right"
// 
// WHY THIS IS DIFFERENT FROM PREORDER:
//   In preorder, we process immediately on pop. Here, we must delay 
//   processing until we've exhausted the left path. The stack holds nodes
//   we've SEEN but not yet PROCESSED.
// 
// PATTERN TO MEMORIZE:
//   curr = root
//   while (curr != null OR stack not empty):
//       while (curr != null):      ← Go left as far as possible
//           push(curr)
//           curr = curr->left
//       curr = pop()               ← Backtrack
//       process(curr)              ← Process current node
//       curr = curr->right         ← Now explore right
// 
// VISUAL TRACE (tree: 1 -> null, 2 -> 3):
//   Step 1: curr=1, push(1), go left → curr=null
//   Step 2: pop() → 1, process(1), go right → curr=2
//   Step 3: curr=2, push(2), go left → curr=3
//   Step 4: curr=3, push(3), go left → curr=null
//   Step 5: pop() → 3, process(3), go right → curr=null
//   Step 6: pop() → 2, process(2), go right → curr=null
//   Result: [1, 3, 2]
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterative {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> result;
        stack<TreeNode*> st;
        TreeNode* curr = root;
        
        while (curr != nullptr || !st.empty()) {
            // Go left as far as possible, pushing nodes onto stack
            while (curr != nullptr) {
                st.push(curr);
                curr = curr->left;
            }
            
            // Backtrack: pop the most recent node
            curr = st.top();
            st.pop();
            
            // Process current node (this is the "in" part of inorder)
            result.push_back(curr->val);
            
            // Now explore the right subtree
            curr = curr->right;
        }
        
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: INORDER TRAVERSAL
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⭐ CRITICAL BST PROPERTY (VERY FREQUENTLY ASKED)                        │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Inorder traversal of a BST yields elements in SORTED (ascending) order. │
// │                                                                         │
// │ This property is used in:                                               │
// │   • Validate BST: Check if inorder is strictly increasing              │
// │   • Kth smallest element: Return kth element in inorder                │
// │   • Convert BST to sorted array: Just do inorder traversal             │
// │   • Find successor/predecessor: Next/prev in inorder sequence          │
// │   • Two Sum in BST: Two-pointer on inorder traversal                   │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree (root == null) → return empty vector                      │
// │ 2. Single node → return [root.val]                                      │
// │ 3. Left-skewed tree → all nodes pushed before any processing            │
// │    - Stack grows to O(n) before first pop                               │
// │ 4. Right-skewed tree → alternating push/pop pattern                     │
// │    - Stack stays O(1) most of the time                                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC144: Binary Tree Preorder Traversal                                   │
// │ LC145: Binary Tree Postorder Traversal                                  │
// │ LC98:  Validate Binary Search Tree (use inorder property!)             │
// │ LC230: Kth Smallest Element in BST (stop at kth in inorder)            │
// │ LC173: BST Iterator (iterative inorder with lazy evaluation)            │
// │ LC285: Inorder Successor in BST                                         │
// │ LC106: Construct Tree from Inorder and Postorder                        │
// │ LC105: Construct Tree from Preorder and Inorder                         │
// │ LC653: Two Sum IV - Input is a BST                                      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "How to validate a BST?"                                             │
// │ A: Inorder traversal, check if strictly increasing. Or pass min/max     │
// │    bounds during recursion.                                             │
// │                                                                         │
// │ Q: "Find kth smallest in BST?"                                          │
// │ A: Do inorder, stop when count reaches k. O(h + k) time.                │
// │                                                                         │
// │ Q: "Implement a BST iterator with O(h) space?"                          │
// │ A: Use iterative inorder pattern. Push all left nodes in constructor.   │
// │    next() pops, processes, then pushes right's left chain.              │
// │                                                                         │
// │ Q: "Can you do O(1) space inorder?"                                     │
// │ A: Yes, Morris Traversal. Create temporary threads to predecessor.      │
// │                                                                         │
// │ Q: "Reconstruct tree from inorder + preorder/postorder?"                │
// │ A: Inorder splits left/right subtrees. Pre/post determines root.        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ INORDER = Left → Root → Right                                           │
// │                                                                         │
// │ RECURSIVE:           ITERATIVE:                                         │
// │   recurse(left)        curr = root                                      │
// │   process(root)        while (curr OR !stack.empty):                    │
// │   recurse(right)         while (curr):     ← drill left                 │
// │                            push(curr)                                   │
// │                            curr = curr->left                            │
// │                          curr = pop()      ← backtrack                  │
// │                          process(curr)     ← process                    │
// │                          curr = curr->right ← go right                  │
// │                                                                         │
// │ TIME: O(n)  |  SPACE: O(h), worst O(n), best O(log n)                   │
// │                                                                         │
// │ MEMORY TRICK: "Drill Left, Pop, Process, Go Right" (DLPR)               │
// │                                                                         │
// │ BST GOLDEN RULE: Inorder of BST = Sorted Array                          │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════