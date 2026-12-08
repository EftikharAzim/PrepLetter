/**
 * ============================================================================
 * LeetCode 108: Convert Sorted Array to Binary Search Tree
 * https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/
 * ============================================================================
 * 
 * PROBLEM STATEMENT:
 * Given an integer array nums where elements are sorted in ascending order,
 * convert it to a height-balanced BST.
 * 
 * A height-balanced BST: depth of left and right subtrees of every node 
 * differ by at most 1.
 * 
 * Example:
 *   Input:  [-10, -3, 0, 5, 9]
 *   Output: 
 *           0
 *          / \
 *        -3   9
 *        /   /
 *      -10  5
 * 
 * ============================================================================
 * KEY INSIGHT: MIDDLE ELEMENT = ROOT
 * ============================================================================
 * 
 * For a balanced BST from sorted array:
 *   - Pick the MIDDLE element as root
 *   - Left half becomes left subtree (recursively)
 *   - Right half becomes right subtree (recursively)
 * 
 * This is essentially binary search in reverse!
 * 
 * ============================================================================
 * APPROACHES:
 *   1. Recursive (Divide & Conquer) — Most natural
 *   2. Iterative with Stack — Simulate recursion (rarely needed)
 * 
 * COMPLEXITY:
 *   Time:  O(n) — visit each element once
 *   Space: O(log n) — recursion depth for balanced tree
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
// APPROACH: Recursive Divide & Conquer
// ═══════════════════════════════════════════════════════════════════════════
// 
// INTUITION:
//   - Middle element becomes root (ensures balance)
//   - Left half [l, mid) becomes left subtree
//   - Right half [mid+1, r) becomes right subtree
//   - Base case: l >= r means empty range, return nullptr
// 
// WHY THIS GUARANTEES BALANCE:
//   Each level splits the remaining elements roughly in half.
//   Tree height = O(log n), and subtree sizes differ by at most 1.
// 
// NOTE ON INTERVAL:
//   Using [l, r) half-open interval is clean: l >= r means empty.
//   Some prefer [l, r] closed interval: l > r means empty.
// 
// TIME: O(n), SPACE: O(log n) recursion depth
// 
// ═══════════════════════════════════════════════════════════════════════════

class Solution {
private:
    TreeNode* build(vector<int>& nums, int left, int right) {
        // Base case: empty range
        if (left >= right) return nullptr;
        
        // Pick middle element as root
        int mid = left + (right - left) / 2;
        TreeNode* root = new TreeNode(nums[mid]);
        
        // Recursively build left and right subtrees
        root->left = build(nums, left, mid);
        root->right = build(nums, mid + 1, right);
        
        return root;
    }
    
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        if (nums.empty()) return nullptr;
        return build(nums, 0, nums.size());  // [0, n) half-open interval
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// INTERVIEW INSIGHTS: CONVERT SORTED ARRAY TO BST
// ═══════════════════════════════════════════════════════════════════════════
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ KEY INSIGHT: BINARY SEARCH IN REVERSE                                   │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Binary search: given BST, find element by going left/right              │
// │ This problem: given sorted array, build BST using same logic!           │
// │                                                                         │
// │ The middle element is what binary search would check first.             │
// │ Making it the root ensures O(log n) search time.                        │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ EDGE CASES TO WATCH FOR                                                 │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ 1. Empty array → return nullptr                                         │
// │ 2. Single element → return single node                                  │
// │ 3. Two elements → one root, one child                                   │
// │ 4. Even vs odd length → middle calculation differs slightly             │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ RELATED LEETCODE PROBLEMS                                               │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ LC109: Convert Sorted List to BST (harder — can't access by index)      │
// │ LC98:  Validate Binary Search Tree                                      │
// │ LC1382: Balance a Binary Search Tree                                    │
// │ LC105: Construct Binary Tree from Preorder and Inorder                  │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ COMMON INTERVIEW FOLLOW-UPS                                             │
// ├─────────────────────────────────────────────────────────────────────────┤
// │ Q: "What if input is a sorted linked list instead of array?" (LC109)    │
// │ A: Can't access middle in O(1). Options:                                │
// │    1. Convert to array first → O(n) space                               │
// │    2. Use slow/fast pointers to find middle → O(n log n) time           │
// │    3. Inorder simulation: build left, create root, build right          │
// │                                                                         │
// │ Q: "Is the answer unique?"                                              │
// │ A: No! For even-length arrays, you can pick left-mid or right-mid.      │
// │    Both produce valid height-balanced BSTs.                             │
// │                                                                         │
// │ Q: "What if the array is not sorted?"                                   │
// │ A: Sort it first! Then apply this algorithm. Total O(n log n).          │
// │                                                                         │
// │ Q: "How would you balance an existing BST?" (LC1382)                    │
// │ A: Do inorder to get sorted array, then use this algorithm.             │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ┌─────────────────────────────────────────────────────────────────────────┐
// │ QUICK REVISION CHEAT SHEET                                              │
// ├─────────────────────────────────────────────────────────────────────────┤
// │                                                                         │
// │ ALGORITHM:                                                              │
// │   build(nums, l, r):                                                    │
// │       if l >= r: return null                                            │
// │       mid = (l + r) / 2                                                 │
// │       root = new Node(nums[mid])                                        │
// │       root.left = build(nums, l, mid)                                   │
// │       root.right = build(nums, mid+1, r)                                │
// │       return root                                                       │
// │                                                                         │
// │ MEMORY TRICK: "Middle becomes root, halves become children"             │
// │                                                                         │
// │ WHY BALANCED: Each split halves the elements → log(n) height            │
// │                                                                         │
// └─────────────────────────────────────────────────────────────────────────┘
//
// ═══════════════════════════════════════════════════════════════════════════