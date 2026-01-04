/**
 * ============================================================================
 * LeetCode 543: Diameter of Binary Tree
 * https://leetcode.com/problems/diameter-of-binary-tree/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree, return the length of the diameter.
 * The diameter is the length of the LONGEST PATH between any two nodes.
 * This path may or may not pass through the root.
 * 
 * ⚠️ Length is measured in NUMBER OF EDGES, not nodes!
 * 
 * Example:
 *         1
 *        / \
 *       2   3
 *      / \
 *     4   5
 *   
 *   Diameter = 3 (path: 4→2→1→3 or 5→2→1→3)
 * 
 * ============================================================================
 * KEY INSIGHT: DIAMETER = LEFT HEIGHT + RIGHT HEIGHT
 * ============================================================================
 * 
 * At each node, the longest path THROUGH that node = leftHeight + rightHeight
 * The diameter is the maximum such value across ALL nodes.
 * 
 * The path might not pass through root! Consider:
 *         1
 *        /
 *       2
 *      / \
 *     3   4
 *    /     \
 *   5       6
 * 
 * Longest path is 5→3→2→4→6 (length 4), which doesn't include root.
 * 
 * ============================================================================
 * APPROACHES:
 *   1. Recursive (Postorder) — Clean and intuitive
 *   2. Iterative (Stack with flag) — Simulates postorder, tricky!
 * 
 * COMPLEXITY:
 *   Time:  O(n) — visit each node once
 *   Space: O(h) — recursion/stack depth
 * 
 * ============================================================================
 */

#include <stack>
#include <unordered_map>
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
// APPROACH 1: Recursive (Postorder DFS)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Modify the "max depth" function to also track diameter at each node.
//   At each node: diameter through this node = leftHeight + rightHeight
//   Keep a global/member variable to track the maximum diameter seen.
// 
// WHY POSTORDER?
//   We need heights of both subtrees BEFORE we can calculate the diameter
//   at the current node. So we process children first (postorder).
// 
// TIME: O(n), SPACE: O(h) recursion stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
private:
    int maxDiameter = 0;
    
    int height(TreeNode* root) {
        if (!root) return 0;
        
        // Get heights of left and right subtrees
        int leftHeight = height(root->left);
        int rightHeight = height(root->right);
        
        // Diameter through this node = left + right heights
        maxDiameter = max(maxDiameter, leftHeight + rightHeight);
        
        // Return height of this subtree
        return 1 + max(leftHeight, rightHeight);
    }
    
public:
    int diameterOfBinaryTree(TreeNode* root) {
        height(root);
        return maxDiameter;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Iterative (Stack with Postorder Simulation)
// ═══════════════════════════════════════════════════════════════════════════
// 
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ⚠️ THIS IS TRICKY — STUDY CAREFULLY                                     │
// └─────────────────────────────────────────────────────────────────────────┘
// 
// CHALLENGE:
//   We need POSTORDER (children before parent) because we need child heights
//   before we can compute the diameter at a node. But postorder is the 
//   hardest traversal to do iteratively!
// 
// SOLUTION: Two-pass with boolean flag
//   Each node is pushed TWICE:
//   - First time (flag=false): Push children, then push self again with flag=true
//   - Second time (flag=true): Children are done, now process this node
// 
// WHY THE FLAG?
//   When we pop a node, we need to know: "Have I already processed my children?"
//   - flag=false: No, push children first, then push me back with flag=true
//   - flag=true: Yes, now I can calculate my height and update diameter
// 
// VISUAL TRACE for tree [1, 2, 3]:
//   Push (1, false)
//   Pop (1, false) → Push (1, true), (3, false), (2, false)
//   Pop (2, false) → Push (2, true) [no children]
//   Pop (2, true)  → height[2]=1, diameter=max(0, 0+0)=0
//   Pop (3, false) → Push (3, true) [no children]
//   Pop (3, true)  → height[3]=1, diameter=max(0, 0+0)=0
//   Pop (1, true)  → height[1]=2, diameter=max(0, 1+1)=2
// 
// TIME: O(n), SPACE: O(n) for height_map + O(h) for stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionIterative {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        if (!root) return 0;
        
        stack<pair<TreeNode*, bool>> stk;  // (node, is_processed)
        unordered_map<TreeNode*, int> heightMap;  // Stores computed heights
        int maxDiameter = 0;
        
        stk.push({root, false});
        
        while (!stk.empty()) {
            auto [node, isProcessed] = stk.top();
            stk.pop();
            
            if (isProcessed) {
                // SECOND VISIT: Children are processed, compute this node
                int leftHeight = node->left ? heightMap[node->left] : 0;
                int rightHeight = node->right ? heightMap[node->right] : 0;
                
                // Update diameter
                maxDiameter = max(maxDiameter, leftHeight + rightHeight);
                
                // Store this node's height
                heightMap[node] = 1 + max(leftHeight, rightHeight);
            } 
            else {
                // FIRST VISIT: Push self back (to process later), then children
                stk.push({node, true});  // Will be processed after children
                
                // Push children (they'll be processed first due to LIFO)
                if (node->right) stk.push({node->right, false});
                if (node->left) stk.push({node->left, false});
            }
        }
        
        return maxDiameter;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: DIAMETER OF BINARY TREE
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: EDGES VS NODES                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Diameter is counted in EDGES, not nodes.                                │
// │ For a path with N nodes, there are N-1 edges.                           │
// │                                                                         │
// │ Since height returns number of nodes, diameter = leftH + rightH         │
// │ (This naturally gives edges because we're adding paths, not nodes)      │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree → return 0                                                │
// │ 2. Single node → return 0 (no edges)                                    │
// │ 3. Skewed tree → diameter = n-1                                         │
// │ 4. Diameter not through root (most important case!)                     │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC104: Maximum Depth of Binary Tree (base for this problem)             │
// │ LC110: Balanced Binary Tree (similar height calculation)                │
// │ LC124: Binary Tree Maximum Path Sum (hardest variant!)                  │
// │ LC1522: Diameter of N-ary Tree                                          │
// │ LC687: Longest Univalue Path                                            │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why can't we just do leftDepth(root) + rightDepth(root)?"           │
// │ A: The longest path might not pass through root! We must check the      │
// │    diameter at EVERY node and take the maximum.                         │
// │                                                                         │
// │ Q: "What's the time complexity if we naively call depth at each node?"  │
// │ A: O(n²) — because for each of n nodes, we traverse its entire subtree. │
// │    Our optimized solution is O(n) by computing height during traversal. │
// │                                                                         │
// │ Q: "What if we need to find the actual path, not just length?"          │
// │ A: Track the path during DFS. When updating max diameter, also store    │
// │    the current node as the "peak" of the longest path.                  │
// │                                                                         │
// │ Q: "How would you solve LC124 (Maximum Path Sum)?"                      │
// │ A: Same pattern! But instead of heights, track max path sums. Also      │
// │    handle negative values by taking max with 0 (can skip branches).     │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ ITERATIVE POSTORDER PATTERN (IMPORTANT FOR INTERVIEWS)                  │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ The "process after children" pattern using a boolean flag:              │
// │                                                                         │
// │   stack<pair<node, bool>> stk;                                          │
// │   push(root, false);                                                    │
// │                                                                         │
// │   while (!stk.empty()) {                                                │
// │       auto [node, done] = stk.top(); stk.pop();                         │
// │                                                                         │
// │       if (done) {                                                       │
// │           // Children processed, now handle this node                   │
// │           process(node);                                                │
// │       } else {                                                          │
// │           stk.push({node, true});    // Come back to me later           │
// │           if (right) stk.push({right, false});                          │
// │           if (left) stk.push({left, false});                            │
// │       }                                                                 │
// │   }                                                                     │
// │                                                                         │
// │ This works because: first visit pushes children, second visit (after    │
// │ children are done) processes the node. LIFO ensures children pop first. │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ CORE IDEA:                                                              │
// │   Diameter at node = leftHeight + rightHeight                           │
// │   Answer = max diameter across ALL nodes                                │
// │                                                                         │
// │ RECURSIVE:                                                              │
// │   int height(node):                                                     │
// │       if (!node) return 0                                               │
// │       left = height(node->left)                                         │
// │       right = height(node->right)                                       │
// │       maxDiameter = max(maxDiameter, left + right)  ← track globally    │
// │       return 1 + max(left, right)                                       │
// │                                                                         │
// │ MEMORY TRICK: "Height + height = diameter, check at every node"         │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════