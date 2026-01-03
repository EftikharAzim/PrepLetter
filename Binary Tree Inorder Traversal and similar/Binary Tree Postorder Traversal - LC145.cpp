/**
 * ============================================================================
 * LeetCode 145: Binary Tree Postorder Traversal
 * https://leetcode.com/problems/binary-tree-postorder-traversal/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given the root of a binary tree, return the postorder traversal of its 
 * nodes' values.
 * 
 * Example:
 *   Input:  root = [1, null, 2, 3]
 *   Output: [3, 2, 1]
 * 
 * ============================================================================
 * POSTORDER DEFINITION: Left → Right → Root
 * ============================================================================
 * 
 * WHY POSTORDER MATTERS:
 *   - Delete/free tree nodes (must delete children before parent)
 *   - Evaluate expression trees (operands before operator)
 *   - Calculate directory sizes (children before parent)
 *   - Dependency resolution (process dependencies first)
 * 
 * COMPLEXITY ANALYSIS (all approaches):
 *   Time:  O(n)  — visit each node exactly once
 *   Space: O(h)  — stack space, where h = tree height
 * 
 * ============================================================================
 * WHY ITERATIVE POSTORDER IS TRICKY:
 * ============================================================================
 * 
 * The core difficulty: We need to process a node AFTER both children, but
 * when we first visit a node, we don't know if we've finished its right
 * subtree yet.
 * 
 * Compare with preorder and inorder:
 *   - Preorder:  Process immediately on first visit → simple
 *   - Inorder:   Process after left is done → track with "go left" loop
 *   - Postorder: Process after BOTH children done → need extra bookkeeping
 * 
 * The question we must answer: "Have I already visited the right child?"
 * 
 * ============================================================================
 * INTERVIEW TALKING POINTS:
 *   1. Know at least ONE iterative approach cold (I recommend Approach 2)
 *   2. Be ready to explain WHY postorder is harder than the others
 *   3. The "modified preorder + reverse" trick shows creative thinking
 *   4. The single-stack approach tests your ability to track state
 * 
 * ============================================================================
 */

#include <vector>
#include <stack>
#include <algorithm>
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
//   Postorder means we fully explore both subtrees before processing the 
//   root. The recursive call stack naturally handles this — the root's
//   processing line executes only after both recursive calls return.
// 
// PATTERN TO MEMORIZE:
//   if (!root) return;
//   recurse(left);
//   recurse(right);
//   process(root);      ← root last (POST-order)
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionRecursive {
private:
    void postorder(TreeNode* root, vector<int>& result) {
        if (!root) return;               // Base case: null node
        
        postorder(root->left, result);   // 1. Traverse left subtree
        postorder(root->right, result);  // 2. Traverse right subtree
        result.push_back(root->val);     // 3. Process root (POST-order)
    }
    
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> result;
        postorder(root, result);
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 2: Modified Preorder + Reverse (RECOMMENDED FOR INTERVIEWS)
// ═══════════════════════════════════════════════════════════════════════════
// 
// THE KEY INSIGHT:
//   Postorder is: Left → Right → Root
//   Preorder is:  Root → Left → Right
//   
//   What if we do a "modified preorder" with Right before Left?
//   Modified preorder: Root → Right → Left
//   
//   Now reverse it: Left → Right → Root  ← That's postorder!
// 
// WHY THIS IS BRILLIANT:
//   - Preorder iterative is easy (we already know it)
//   - Just swap the push order (left first, then right)
//   - Reverse at the end
//   - Total trick: Transform hard problem into easy problem + O(n) reverse
// 
// PATTERN TO MEMORIZE:
//   Same as preorder, but:
//   1. Push LEFT first, then RIGHT (opposite of preorder)
//   2. Reverse the result at the end
// 
// COMPLEXITY: Still O(n) time, O(n) space for result storage anyway
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionModifiedPreorder {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> result;
        if (!root) return result;
        
        stack<TreeNode*> st;
        st.push(root);
        
        while (!st.empty()) {
            TreeNode* node = st.top();
            st.pop();
            
            result.push_back(node->val);  // Process current (like preorder)
            
            // Push LEFT first, then RIGHT (opposite of preorder!)
            // This gives us: Root → Right → Left
            if (node->left) st.push(node->left);
            if (node->right) st.push(node->right);
        }
        
        // Reverse to get: Left → Right → Root (postorder!)
        reverse(result.begin(), result.end());
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 3: Single Stack with Previous Pointer (TRUE ITERATIVE)
// ═══════════════════════════════════════════════════════════════════════════
// 
// THE CORE PROBLEM:
//   When we pop a node, we need to know: "Did I already visit its right 
//   child?" If yes, process it. If no, we need to explore right first.
// 
// THE SOLUTION:
//   Track the previously processed node. If prev == node->right, we know
//   we just finished the right subtree, so it's safe to process this node.
// 
// THREE CASES WHEN WE PEEK AT TOP:
//   1. Left child exists and unvisited  → Go left
//   2. Right child exists and unvisited → Go right  
//   3. Both children visited (or null)  → Process and pop
// 
// HOW TO CHECK "UNVISITED":
//   - If prev is null, we haven't processed anything yet
//   - If prev == left child, we just came from left → now check right
//   - If prev == right child, we just came from right → ready to process
// 
// PATTERN TO MEMORIZE:
//   prev = null
//   while (stack not empty):
//       curr = peek()
//       if (going down - left/right child unvisited):
//           push left or right
//       else (going up - children done):
//           process curr
//           pop()
//           prev = curr
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionSingleStack {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> result;
        if (!root) return result;
        
        stack<TreeNode*> st;
        st.push(root);
        TreeNode* prev = nullptr;  // Track last processed node
        
        while (!st.empty()) {
            TreeNode* curr = st.top();
            
            // GOING DOWN: We haven't visited children yet
            // Check: prev is null, OR prev is an ancestor (not a child)
            bool goingDown = (prev == nullptr) || 
                             (prev->left == curr) || 
                             (prev->right == curr);
            
            if (goingDown) {
                // Try to go left first, then right
                if (curr->left) {
                    st.push(curr->left);
                } else if (curr->right) {
                    st.push(curr->right);
                } else {
                    // Leaf node: process it
                    result.push_back(curr->val);
                    st.pop();
                    prev = curr;
                }
            }
            // GOING UP: We just finished a subtree
            else {
                // Did we just finish the left subtree? Try right next.
                if (curr->right && prev != curr->right) {
                    st.push(curr->right);
                } else {
                    // Finished both subtrees: process current node
                    result.push_back(curr->val);
                    st.pop();
                    prev = curr;
                }
            }
        }
        
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// APPROACH 4: Two Stacks (Conceptually Cleaner)
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   Use one stack for traversal, another to collect nodes in reverse 
//   postorder. Then pop from the second stack to get correct order.
// 
//   Stack 1: Traversal stack (push root, then left, then right)
//   Stack 2: Output stack (collects in Root→Right→Left order)
//   
//   Pop from Stack 2: gives Left→Right→Root (postorder!)
// 
// WHY TWO STACKS WORK:
//   - First stack does: Root → Right → Left (modified preorder)
//   - Second stack reverses this implicitly via LIFO
// 
// TRADE-OFF: Uses O(n) extra space for second stack
// 
// ═══════════════════════════════════════════════════════════════════════════

class SolutionTwoStacks {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> result;
        if (!root) return result;
        
        stack<TreeNode*> st1, st2;
        st1.push(root);
        
        // Phase 1: Traverse and push to st2 in Root→Right→Left order
        while (!st1.empty()) {
            TreeNode* node = st1.top();
            st1.pop();
            st2.push(node);  // Collect in reverse order
            
            // Push left first, so right is processed first (for Root→R→L)
            if (node->left) st1.push(node->left);
            if (node->right) st1.push(node->right);
        }
        
        // Phase 2: Pop from st2 to get Left→Right→Root order
        while (!st2.empty()) {
            result.push_back(st2.top()->val);
            st2.pop();
        }
        
        return result;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// SUMMARY: WHICH APPROACH TO USE IN INTERVIEWS?
// ═══════════════════════════════════════════════════════════════════════════
// 
// RECOMMENDED: Approach 2 (Modified Preorder + Reverse)
//   - Easiest to remember under pressure
//   - Shows creative problem transformation
//   - Interviewer may appreciate the insight
// 
// IF ASKED FOR "TRUE" ITERATIVE: Approach 3 (Single Stack with Prev)
//   - Demonstrates deeper understanding of the traversal
//   - More complex but shows mastery
// 
// FOR QUICK EXPLANATION: Approach 4 (Two Stacks)
//   - Conceptually clear
//   - Easy to trace on whiteboard
// 
// ═══════════════════════════════════════════════════════════════════════════


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: POSTORDER TRAVERSAL
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty tree (root == null) → return empty vector                      │
// │ 2. Single node → return [root.val]                                      │
// │ 3. Skewed tree → tests stack depth, ensure no stack overflow            │
// │ 4. When using prev pointer: handle leaf nodes specially                 │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC144: Binary Tree Preorder Traversal                                   │
// │ LC94:  Binary Tree Inorder Traversal                                    │
// │ LC590: N-ary Tree Postorder Traversal                                   │
// │ LC106: Construct Tree from Inorder and Postorder                        │
// │ LC124: Binary Tree Maximum Path Sum (postorder-like: compute children   │
// │        first, then combine at parent)                                   │
// │ LC543: Diameter of Binary Tree (postorder: need children heights first) │
// │ LC110: Balanced Binary Tree (postorder: check heights bottom-up)        │
// │ LC337: House Robber III (postorder DP on tree)                          │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "Why is iterative postorder harder?"                                 │
// │ A: We need to process root AFTER both children, but when we first see   │
// │    it, we don't know if right subtree is done. Need extra state.        │
// │                                                                         │
// │ Q: "What's postorder useful for?"                                       │
// │ A: Deleting trees (children before parent), evaluating expression       │
// │    trees, calculating subtree properties (size, height).                │
// │                                                                         │
// │ Q: "Calculate tree height iteratively?"                                 │
// │ A: Use postorder with height tracking at each node.                     │
// │                                                                         │
// │ Q: "Delete all nodes in a tree?"                                        │
// │ A: Must use postorder — delete children before parent to avoid          │
// │    dangling pointers or memory leaks.                                   │
// │                                                                         │
// │ Q: "Given inorder and postorder, reconstruct tree?"                     │
// │ A: Last element of postorder is root. Find in inorder to split.         │
// │    Recurse with appropriate subarrays. (LC106)                          │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ POSTORDER = Left → Right → Root                                         │
// │                                                                         │
// │ RECURSIVE:           ITERATIVE (TRICK):                                 │
// │   recurse(left)        Do MODIFIED PREORDER:                            │
// │   recurse(right)         push(root)                                     │
// │   process(root)          while !empty:                                  │
// │                            pop → add to result                          │
// │                            push(LEFT)   ← opposite of preorder!         │
// │                            push(RIGHT)                                  │
// │                          REVERSE result                                 │
// │                                                                         │
// │ INSIGHT: reverse(Root→Right→Left) = Left→Right→Root = Postorder        │
// │                                                                         │
// │ TIME: O(n)  |  SPACE: O(h) + O(n) for result                            │
// │                                                                         │
// │ MEMORY TRICK: "Preorder but Opposite, then Flip"                        │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════


// ═══════════════════════════════════════════════════════════════════════════
// MASTER REFERENCE: ALL THREE DFS TRAVERSALS
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌───────────┬─────────────┬─────────────────────┬────────────────────────┐
// │ Traversal │ Order       │ Iterative Pattern   │ Use Case               │
// ├───────────┼─────────────┼─────────────────────┼────────────────────────┤
// │ Preorder  │ Root→L→R    │ pop, push R, push L │ Copy tree, serialize   │
// │ Inorder   │ L→Root→R    │ drill left, pop, R  │ BST → sorted, validate │
// │ Postorder │ L→R→Root    │ reverse trick       │ Delete, eval expr tree │
// └───────────┴─────────────┴─────────────────────┴────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RECONSTRUCTING TREES FROM TRAVERSALS                                    │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ You need TWO traversals, and one MUST be inorder:                       │
// │                                                                         │
// │   • Preorder + Inorder  → Unique tree (LC105)                           │
// │   • Postorder + Inorder → Unique tree (LC106)                           │
// │   • Preorder + Postorder → NOT unique (ambiguous for single-child)      │
// │                                                                         │
// │ WHY? Inorder tells you which nodes are left/right of root.              │
// │      Pre/Post tells you which node is root.                             │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ BFS vs DFS - WHEN TO USE WHICH?                                         │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ USE DFS (Pre/In/Post) WHEN:                                             │
// │   • Need to explore full subtree before siblings                        │
// │   • Space is constrained (O(h) vs O(w))                                 │
// │   • Problem has recursive substructure                                  │
// │   • Need to backtrack (path problems)                                   │
// │                                                                         │
// │ USE BFS (Level Order) WHEN:                                             │
// │   • Need level-by-level processing                                      │
// │   • Finding shortest path in unweighted graph/tree                      │
// │   • Need to process all nodes at same depth together                    │
// │   • Tree is very deep but narrow (DFS might overflow)                   │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════