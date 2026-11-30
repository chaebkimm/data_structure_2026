# Chapter 12. Binary Search and Binary Search Trees

To find a data item, we need a way to decide where it could still be. In a sorted array, a comparison with the middle item rules out one side of the range. A binary search tree stores that split in its child links: smaller data to the left, larger data to the right. Following those links finds either the item or the place where it belongs, and a new item can be attached there without moving any other.

## Thinking logically

### How far do we have to look?

Start at the first active data item in the array and compare each data item with the target in turn. Return the index of the first match. If the last active data item is checked without a match, the target is absent. This linear search works whatever order the data are stored in, because it never skips data. That is also its cost: when the target is last or absent, we look at all the data.

### Which positions can we rule out at once?

In an ascending array, all data before the middle are at most as large as the middle data item, and all data after it are at least as large. So if the target is larger than the middle data item, it is larger than everything before the middle as well, and the search continues strictly to the right. If it is smaller, the search continues strictly to the left. Equality ends the search immediately. Repeat this decision on the remaining range; when the range becomes empty, the target is absent.

### What lets us choose a child the same way?

At every node of a binary search tree, all data in the left subtree are smaller than the node's own item, and all data in the right subtree are larger. The node plays the role of the middle item: one comparison either finds the target or selects the only subtree that could contain it. Because the ordering is strict, an equal item has no place in either subtree, so each distinct item is stored once.

### How do we build a balanced tree from a sorted array?

Take a sorted array with no repeated items. Choose the middle item as the root. Use the data before it to build the left subtree and the data after it to build the right subtree, applying the same rule to each range. An empty range gives an empty subtree. At each split the two ranges differ in size by at most one, which keeps the tree balanced: no path from the root is longer than it has to be. A search in this tree makes the same comparisons as binary search in the array.

### Where does a tree search end?

Start at the root. On equality, return the current node's index. Otherwise follow the child selected by the comparison. An empty link ends an unsuccessful search, because every other subtree has already been ruled out; that empty link is also the one place where the target would belong.

### Where should a new key go?

Follow the search path and remember the parent at each step. If the key is present, return its existing node. If the path ends at an empty link, attach a new leaf there. In an empty tree, that leaf becomes the root. Attaching the leaf changes a single link. Inserting into the sorted array itself would require shifting each larger key to make room.

### In what order can we read all the keys?

Read the left subtree, visit the node, then read the right subtree. Applying this order recursively visits every smaller key before its parent and every larger key after it. The result is ascending order. This is inorder traversal.

### How do we remove a node with at most one child?

Clear the incoming link when removing a leaf. When the node has one child, redirect the incoming link to that child. Every key under the child already fits the range inherited from the removed node. If the removed node was the root, the child becomes the root. Removing the only node leaves an empty tree.

### Which key can replace a node with two children?

Take the smallest key in the right subtree, found by following left links from that subtree's root. It is the inorder successor. Copy its key into the node being removed, then remove the successor from its old position. The successor has no left child, so its right child, if present, can take its place. The replacement key is larger than the entire left subtree and smaller than every key remaining on the right.

## Calculating efficiency

### How much work does it take to search an array?

Linear search can inspect all n active entries. Its worst-case work grows linearly with n. Each unequal comparison in binary search leaves at most half the previous range, so its worst-case work grows logarithmically. Both searches keep only a fixed number of indices.

### What determines the length of a tree search?

Search and insertion follow one path. In a nonempty tree of edge height h, either operation visits at most h + 1 existing nodes. A balanced tree has logarithmic height. Insertion preserves key order but does not restore balance. A tree with only one child at each internal node has linear height. Attaching a leaf takes constant work once its parent is known.

### What does it cost to build and store the tree?

Midpoint construction allocates one node per key, so building a tree of n keys takes linear time and occupies n node slots. The balanced splits give logarithmic recursion depth. The input array and node pool each reserve fixed capacity. Iterative search and insertion use constant working space in addition to those arrays.

## Glossary

### Linear search

A search that checks active entries in sequence until it finds the target or reaches the end.

### Binary search

A search that narrows a sorted range by comparing the target with its middle key.

### Binary search tree

A binary tree whose left and right subtrees at every node contain smaller and larger keys, respectively.

### Node pool

An array reserved for node records. Each record contains a key and two child indices.

### Search path

The sequence of nodes visited from the root while looking for a key.

### Inorder

The traversal order that visits a node between its left and right subtrees.

### Inorder successor

The next node in inorder traversal. When a node has a right subtree, its successor is the leftmost node in that subtree.

## Invariant

### Which array positions can still hold the key?

Before each midpoint comparison, any matching entry lies between the inclusive search bounds. The ordering of the array justifies excluding both the midpoint and the positions beyond it on the discarded side. Equal bounds leave one entry to check. Crossed bounds mean the range is empty.

### What do earlier turns tell us about a child position?

A right turn establishes a strict lower bound. A left turn establishes a strict upper bound. Each later turn narrows the permitted range. A missing key fits the bounds of every ancestor on its search path, so inserting it at the final empty link preserves the ordering throughout the tree.

### Which indices lead to nodes?

Allocated slots extend from the start of the pool up to the first free slot. Each root or child index identifies an allocated slot or holds the empty-link marker `-1`. Building a subtree obtains its child indices before allocating the parent. Inserting a leaf takes the next free slot, so the existing indices stay valid. Resetting the pool discards the old trees.

## Coding plan

### How do we scan the active entries?

Advance from `front` through `rear`, including both endpoints. Return the matching array index on equality. Return `-1` when the active range has been exhausted.

### How do we narrow the range?

Keep local copies of the lower and upper bounds. Check the midpoint while the lower bound is at most the upper bound. After an unequal comparison, move one bound past the midpoint so that every iteration reduces the range.

### How do we allocate a node?

Check for space before writing. Reserve the next free slot, store the key and the two child indices, and return the slot index. If the pool is full, return `-1`.

### What must each construction call return?

Return the root index of the subtree built from the supplied range. An empty range returns `-1` and uses no slot. A nonempty range requires strictly increasing keys and enough free slots for the entire range. Recursive calls allocate the left and right subtrees before the parent. If space runs out, those earlier allocations remain in the pool.

### How do we follow a search path?

Keep the current node index. Check it for the empty-link marker before reading the record. A match returns the current index. Each unequal comparison replaces the index with the appropriate child link.

### Which index do we keep when we insert?

Save the parent index before moving to a child. An existing key returns its node index even when the pool is full. A missing key requires a free slot. If allocation fails, the child link stays empty. Save the first successful insertion into an empty tree as its root. Later successful insertions return the node holding the requested key.

## New C syntax explained

### Which middle position does integer division choose?

The two indices in `(low + high) / 2` are nonnegative when the range is nonempty. Integer division discards the fractional part, selecting the lower middle position when the range has even length.

### Why does the new node get the old count?

The value of `nodes_size++` is the count before it increases. That count is the index of the free slot being reserved. After the increment, the count points one position beyond the newly allocated node.

### How does a child link become the next position?

The field `nodes[i].right` contains the right child's pool index. Assigning it to `i` moves the search to that child. The left link works the same way. The loop checks the new index before accessing the next record.

## C implementation

The [lab source](lab.c) groups the operations around two kinds of index. `linear_search` and `binary_search` return array indices. `new_node` reserves a node slot, and `convert_bst` returns the root index of the tree it builds. `bst_search` and `bst_add` take a root index and return the index of the node holding the requested key on success.

[Korean edition](textbook_korean.md)
