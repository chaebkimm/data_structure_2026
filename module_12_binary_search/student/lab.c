/*
 * Searching sorted data three ways: linear search, binary search,
 * and a binary search tree (BST) built from the same array.
 *
 * The tree uses no malloc. Its nodes live in a fixed array (nodes[]) and
 * refer to each other by index, not by pointer; -1 means "no node".
 * Insertion and removal use a pointer only to remember which link to change.
 */

enum { CAP = 12 };                    // capacity of arr[] and of the node pool

int arr[CAP] = {1, 3, 5, 7, 9, 11};   // sorted ascending; unused slots are 0
int front = 0, rear = 5;              // valid data is arr[front..rear], inclusive

/*
 * Linear search: check each element from front to rear, in order.
 * Returns the index of target in arr[], or -1 if it is not there.
 * Works on unsorted data too.
 */
int linear_search(int target) {
    for (int i = front; i <= rear; i++) {
        if (arr[i] == target) { return i; }
    }
    return -1;                        // checked every element: not found
}

/*
 * Binary search: compare with the middle element and discard the half
 * that cannot contain target. Requires arr[] to be sorted ascending.
 * Returns the index of target in arr[], or -1 if it is not there.
 */
int binary_search(int target) {
    int low = front;                  // if target is present, it is in arr[low..high]
    int high = rear;
    while (low <= high) {             // the range still has elements
        int mid = (low + high) / 2;   // middle index (rounds down)
        if (target == arr[mid]) {
            return mid;
        } else if (target < arr[mid]) {
            high = mid - 1;           // target can only be in the left half
        } else {
            low = mid + 1;            // target can only be in the right half
        }
    }
    return -1;                        // the range became empty: not found
}

/*
 * One tree node. left and right are indexes into nodes[], not pointers;
 * -1 means there is no child on that side.
 */
struct Tree_Node {
    int data;
    int left;
    int right;
};

struct Tree_Node nodes[CAP];          // node pool: every node of the tree lives here
int nodes_size = 0;                   // nodes used so far, which is also the next free slot

/*
 * Take the next free slot in nodes[] and fill it in.
 * Returns the new node's index, or -1 if the pool is full.
 */
int new_node(int val, int l, int r) {
    if (nodes_size == CAP) { return -1; }
    int i = nodes_size++;             // use slot i, then advance the counter
    nodes[i].data = val;
    nodes[i].left = l;
    nodes[i].right = r;
    return i;
}

/*
 * Build a balanced BST from the sorted range arr[low..high].
 * The middle element becomes the root, the elements before it form the
 * left subtree, and the elements after it form the right subtree.
 * Returns the index of the subtree's root, or -1 for an empty range.
 *
 * Requires:
 *   - arr[low..high] is strictly increasing (sorted, no duplicates).
 *     A repeated value would get two nodes.
 *   - nodes[] has a free slot for every element in the range. With fewer,
 *     the build returns -1 and uses up the slots that were left.
 *
 * Children are created before their parent (post-order), so the root of
 * the whole tree is the last node created. Keep the returned index:
 *     int root = convert_bst(front, rear);
 */
int convert_bst(int low, int high) {
    if (low > high) { return -1; }         // empty range -> empty subtree
    int mid = (low + high) / 2;
    int l = convert_bst(low, mid - 1);     // values smaller than arr[mid]
    int r = convert_bst(mid + 1, high);    // values larger than arr[mid]
    return new_node(arr[mid], l, r);
}

/*
 * Search a BST for val. root is the address of the link that leads to the
 * tree's root: usually the variable that holds the root index, as in
 * bst_search(&root, val).
 * Smaller values are in the left subtree and larger values in the right,
 * so each comparison moves one level down the tree.
 * Returns the address of the link where the search ends: the link that
 * leads to val's node, or the empty link where val belongs. So
 * *bst_search(&root, val) is the index of val's node, or -1 if val is
 * not there.
 */
int *bst_search(int *root, int val) {
    int *ptr = root;
    /* stop searching if the node is empty or the value is found */
    while (*ptr != -1 && val != nodes[*ptr].data) {
        if (val < nodes[*ptr].data) {
            ptr = &nodes[*ptr].left;
        } else {
            ptr = &nodes[*ptr].right;
        }
    }
    return ptr;
}

/*
 * Insert val into a BST. root is the address of the link that leads to the
 * tree's root: usually the variable that holds the root index, as in
 * bst_add(&root, val). An empty tree needs no special case, because the
 * new node's index is stored through that address.
 * Nothing is returned. If val is already in the tree, or the node pool is
 * full, the tree is left unchanged; use bst_search to check afterwards.
 */
void bst_add(int *root, int val) {
    int *ptr = bst_search(root, val);  // find the link that leads to val's node
    if (*ptr != -1) { return; }        // val is already in the tree: do nothing
    // *ptr == -1 here: this is the empty link where val belongs.
    *ptr = new_node(val, -1, -1);
}

/*
 * Inorder traversal of the BST whose root is node i: the left subtree,
 * then the node, then the right subtree. Reads the values in ascending
 * order. Put whatever should be done with each value where it is read.
 */
void inorder_traversal(int i) {
    if (i == -1) { return; }              // empty subtree: nothing to read
    inorder_traversal(nodes[i].left);
    int value = nodes[i].data;            // the next value in ascending order
    (void)value;                          // nothing is done with it yet
    inorder_traversal(nodes[i].right);
}

/*
 * Remove the node that the link *ptr leads to. ptr is the address of that
 * link: a parent's left or right field, or the variable that holds the
 * root index, as in bst_delete(&root). Does nothing if the link is empty.
 *
 * With at most one child, the link is redirected to that child, or to -1
 * if there is none. With two children, the node takes the value of its
 * inorder successor, the leftmost node of its right subtree, and the
 * successor is removed instead. The successor has no left child, so the
 * first case removes it.
 *
 * The removed node's slot stays in the pool and is not reused.
 */
void bst_delete(int *ptr) {
    if (*ptr == -1) { return; }       // empty link: there is no node to remove
    if (nodes[*ptr].left == -1) {
        *ptr = nodes[*ptr].right;     // no left child: the right child, or -1, takes its place
        return;
    }
    if (nodes[*ptr].right == -1) {
        *ptr = nodes[*ptr].left;      // only a left child: it takes the node's place
        return;
    }
    int *next = &nodes[*ptr].right;   // the link that leads to the successor
    while (nodes[*next].left != -1) {
        next = &nodes[*next].left;
    }
    nodes[*ptr].data = nodes[*next].data;
    bst_delete(next);                 // the successor has at most one child
}
