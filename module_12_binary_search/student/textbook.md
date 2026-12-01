# Chapter 12. Binary Search and Binary Search Trees

To find a data item, we need a way to decide where it could still be. In a sorted array, a comparison with the middle item rules out one side of the range. A binary search tree stores that split in its child links: smaller data to the left, larger data to the right. Following those links finds either the item or the place where it belongs, and a new item can be attached there without moving any other.

## Thinking logically

### How far do we have to look?

Compare each data item with the target in turn. When the data are in no particular order, a mismatch says nothing about any other item, so none can be skipped: the target is absent only after every item has been checked. 

### Which positions can we rule out at once?

In an ascending array, all data before the middle are at most as large as the middle data item, and all data after it are at least as large. So if the target is larger than the middle data item, it is larger than everything before the middle as well, and the search continues to the right. If it is smaller, the search continues to the left. 

### What lets us choose a child the same way?

At every node of a binary search tree, all data in the left subtree are smaller than the node's own item, and all data in the right subtree are larger. The node plays the role of the middle item: one comparison either finds the target or selects the only subtree that could contain it. Because the ordering is strict, an equal item has no place in either subtree, so each distinct item is stored once.

### How do we build a balanced tree from a sorted array?

Take a sorted array with no repeated items. Choose the middle item as the root: everything before it is smaller and everything after it is larger, so the ordering holds, and the two sides differ in size by at most one, so the tree is balanced. Build the left subtree from the data before it and the right subtree from the data after it, applying the same rule to each non-empty range.

### Where does a tree search end?

Start at the root and follow, at each node, the child selected by the comparison. The search ends either at the node that holds the target or at an empty link. An empty link means the target is absent, because every other subtree has already been ruled out; that empty link is also the one place where the target would belong.

### Where should a new item go?

Search for the new item first. If the search finds it, nothing is added, since each distinct item is stored once. Otherwise the search ends at an empty link, and the new item is attached there. 

### In what order can we read all the nodes?

Inorder traversal reads the left subtree, then the node, then the right subtree, and reads each subtree the same way. At the root, this puts everything smaller before the root's item and everything larger after it. The same holds inside every subtree, so the items come out in ascending order.

### How do we remove a node with at most one child?

Remove the node by making the link that led to it lead to its child instead, or to nothing if it is a leaf. Everything under that child was already on the correct side of every node above, so the ordering still holds. The same rule covers the root: its child becomes the new root, and removing the only node leaves an empty tree.

### What can replace the item in a node with two children?

The replacement must be larger than everything in the left subtree and smaller than everything else in the right subtree. The smallest item in the right subtree is exactly that; it is found by following left links from that subtree's root, and it is the inorder successor of the item being removed. Copy it into the node, then remove it from its old position. Being the smallest on its side, it has no left child, though it may have a right one, so the previous rule removes it.

## Calculating efficiency

### How much work does it take to search an array?

Measure the work by the number of comparisons with the target. Checking each item in turn takes up to n comparisons for n items, and it takes all of them when the target is last or absent. In a sorted array, each comparison with the middle item leaves at most half of the range, so after k comparisons at most n/2ᵏ items remain. The range is empty once 2ᵏ exceeds n, which takes about log₂ n comparisons.

### What determines the length of a tree search?

A tree search makes one comparison at each node on its path, so the longest search takes one more comparison than the height of the tree. In the balanced tree built from a sorted array, each step down leaves at most half of the items below, so the height is about log₂ n, the same as binary search. But if sorted data are inserted one at a time into an empty tree, every new item goes to the right of the last one: the tree becomes a single chain, and a search can take n comparisons, no better than checking each item in turn.

### What does it cost to add an item?

Both structures must first find the place, which takes a search. A sorted array must then move every larger item one position to make room, which can be up to n moves however fast the search was. A tree changes one link. So adding to a tree costs only the search, about log₂ n comparisons while the tree stays balanced. Removal costs the same as adding: a search, then one link changed. Keeping a tree balanced as items are added and removed needs extra rules that this chapter does not cover. 

### What does it cost to build and store the tree?

Building the balanced tree handles each item once: it becomes the middle of exactly one range, and making its node and attaching its two subtrees is a fixed amount of work. So the whole build takes about n steps, with no comparisons between items, because the sorted array already says which item is the middle. Storing the tree takes one node per item, and each node holds two links besides its item, so the tree stores three values for every one in the array.

## Glossary

### Linear search

A search that checks each item in turn until it finds the target or reaches the end.

### Target

The data item being searched for.

### Ascending order

Arranged so that no item is smaller than the one before it. Repeated items are allowed.

### Binary search

A search that narrows a sorted range by comparing the target with its middle item.

### Range

The part of the array in which the target could still be.

### Binary search tree

A binary tree in which, at every node, the left subtree contains only data smaller than the node's item and the right subtree only data larger.

### Ordering

The rule that makes a binary tree a binary search tree: at every node, smaller data on the left and larger data on the right. Unlike a sorted array, a binary search tree cannot hold the same item twice.

### Balanced tree

A tree whose height is close to the smallest possible for its number of items, about log₂ n.

### Chain

A tree in which every node has at most one child. Its height is one less than the number of items.

### Search path

The sequence of nodes visited from the root while looking for an item.

### Height

The number of links on the longest path from the root.

### Empty link

A child link that leads to no node. An unsuccessful search ends at one, and a new item is attached at one.

### Inorder

The traversal order that visits a node between its left and right subtrees.

### Inorder successor

The node that follows a given node in inorder traversal. When a node has a right subtree, its successor is the leftmost node in that subtree.

### Node pool

The array `nodes` in which every node is stored

### Slot

One position in the node pool

### Active range

The part of the array in use.

## Invariant

### Which array positions can still hold the target?

Before each midpoint comparison, any matching item lies between the inclusive search bounds. The ordering of the array justifies excluding both the midpoint and the positions beyond it on the discarded side. Equal bounds leave one item to check. Crossed bounds mean the range is empty.

### What do earlier turns tell us about a child position?

A right turn establishes a strict lower bound. A left turn establishes a strict upper bound. Each later turn narrows the permitted values. A missing item fits the bounds of every ancestor on its search path, so inserting it at the final empty link preserves the ordering throughout the tree.

### Which indices lead to nodes?

Allocated slots extend from the start of the pool up to the first free slot. Each root or child index identifies an allocated slot or holds the empty-link marker `-1`. Building a subtree obtains its child indices before allocating the parent. Inserting a leaf takes the next free slot, so the existing indices stay valid. Removing a node changes one link and frees no slot, so a slot can stay allocated with no link leading to it. Resetting the pool discards the old trees.

## Coding plan

### How do we scan the active entries?

Advance from `front` through `rear`, including both endpoints, comparing each item with the target. Return the array index of the first match. Return `-1` when the active range has been exhausted.

### How do we narrow the range?

Keep local copies of `front` and `rear` as the lower and upper bounds. While the lower bound is at most the upper bound, compare the target with the item at the midpoint, and return the midpoint on equality. After an unequal comparison, move one bound past the midpoint so that every iteration reduces the range. Return `-1` once the bounds cross.

### How do we allocate a node?

Check for space before writing. Reserve the next free slot, store the item and the two child indices, and return the slot index. If the pool is full, return `-1`.

### What must each construction call return?

Return the root index of the subtree built from the supplied range. An empty range returns `-1` and uses no slot. A non-empty range requires strictly increasing items and enough free slots for the entire range. Recursive calls allocate the left and right subtrees before the parent. If space runs out, those earlier allocations remain in the pool, and the call returns `-1`.

### How do we follow a search path?

Keep the current node index, starting from the root index. Check it for the empty-link marker before reading the node; finding the marker returns `-1`. A match between the target and the node's item returns the current index. Each unequal comparison replaces the index with the appropriate child link.

### Which link do we remember when we insert?

Walk down as in a search, and before each step remember the address of the child link about to be followed. An existing item returns its node index even when the pool is full. A missing item requires a free slot, and its index is stored through the remembered address, which is the empty link where the search ended. If allocation fails, the link stays empty and the call returns `-1`. In an empty tree no link was followed, so nothing is stored: save the index returned by that first successful insertion as the root. Later successful insertions return the index of the node holding the item, which must not replace the root.

### How do we visit every node in order?

Take a root index. An empty link, `-1`, ends the call at once. Otherwise traverse the left child, read the node's item, then traverse the right child, each traversal being a call of the same function. The lab source only reads the item; what to do with it is left open.

### How do we remove a node through its link?

Take the address of the link that leads to the node: the variable holding the root index, or a parent's left or right field. An empty link means there is nothing to remove. If the node has at most one child, store that child's index, or `-1`, through the address. If it has two, follow the right link once and then left links, keeping the address of each link followed, until the node reached has no left child. Copy that node's item into the node being emptied, then remove it through the address just kept, which is the first case again. The removed node's slot is not returned to the pool.

## New C syntax explained

### Which middle position does integer division choose?

The two indices in `(low + high) / 2` are non-negative when the range is non-empty, so integer division, which discards the fractional part, rounds down. The result is the midpoint: the exact middle of a range with an odd number of items, and the lower of the two middle positions when the number is even.

### Why does the new node get the old count?

With `++` written after the name, the value of `nodes_size++` is the count before it increases. Slots are numbered from `0`, so that count is the index of the first free slot, the one being reserved. After the increment, the count is again the index of the next free slot.

### How does a child link become the next position?

The expression `nodes[i].right` selects the node in slot `i` and reads its `right` field, which holds the right child's index in the pool. Assigning that to `i` moves the search to the child. The left link works the same way. The loop checks the new index against `-1` before reading the next node.

### How can a variable remember a link?

`&nodes[i].left` is the address of the left link of the node in slot `i`, and an `int *` variable such as `ptr` can hold it. `*ptr` then means that link itself: reading `*ptr` gives the child's index, and assigning to `*ptr` changes the link in the pool. `NULL` is the value of a pointer that holds no address. The address of the variable holding the root index, `&root`, works the same way, which is how removal can change the root.

### Why is `value` cast to `void`?

In `inorder_traversal` the item is read into `value` and not used. `(void)value;` evaluates the variable and discards it, which tells the compiler that leaving it unused is deliberate.

## C implementation

### Data in an array

```c
#include <stdlib.h>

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
```

### Linear search

```c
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
```

### Binary search

```c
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
```

### Tree node

```c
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
```

### Build binary search tree

```c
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
```

### Search in binary search tree

```c
/*
 * Search the BST whose root is node i for val.
 * Smaller values are in the left subtree and larger values in the right,
 * so each comparison moves one level down the tree.
 * Returns the index of the node holding val, or -1 if it is not there.
 */
int bst_search(int i, int val) {
    while (i != -1) {                 // stop after stepping onto an empty link
        if (val == nodes[i].data) {
            return i;
        } else if (val < nodes[i].data) {
            i = nodes[i].left;
        } else {
            i = nodes[i].right;
        }
    }
    return -1;
}
```

### Add data to binary search tree

```c
/*
 * Insert val into the BST whose root is node i.
 * Returns the index of the node holding val:
 *   - the existing node, if val is already in the tree (nothing is added)
 *   - the new node, otherwise
 *   - -1, if the node pool is full
 * If the tree is empty (i == -1), the new node is the root, so the caller
 * must keep the returned index as the root.
 */
int bst_add(int i, int val) {
    int *ptr = NULL;                  // the link that led to node i; NULL while i is the root
    while (i != -1) {                 // walk down exactly as bst_search does
        if (val == nodes[i].data) {
            return i;                 // duplicate: do not insert it again
        }
        if (val < nodes[i].data) {
            ptr = &nodes[i].left;
        } else {
            ptr = &nodes[i].right;
        }
        i = *ptr;
    }
    // i == -1 here: *ptr is the empty link where val belongs.
    // Allocating only now means a duplicate never uses up a slot.
    int node = new_node(val, -1, -1);
    if (ptr != NULL) {                // ptr == NULL means the tree was empty
        *ptr = node;                  // if the pool is full, node is -1 and the link stays -1
    }
    return node;
}
```

### Inorder traversal

```c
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
```

### Delete data from binary search tree

```c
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
    int i = *ptr;
    if (i == -1) { return; }          // empty link: there is no node to remove
    int l = nodes[i].left;
    int r = nodes[i].right;
    if (l == -1 || r == -1) {
        if (l == -1) {
            *ptr = r;                 // no left child: the right child, or -1, takes its place
        } else {
            *ptr = l;                 // only a left child: it takes the node's place
        }
        return;
    }
    int *next = &nodes[i].right;      // the link that leads to the successor
    while (nodes[*next].left != -1) {
        next = &nodes[*next].left;
    }
    nodes[i].data = nodes[*next].data;
    bst_delete(next);                 // the successor has at most one child
}
```