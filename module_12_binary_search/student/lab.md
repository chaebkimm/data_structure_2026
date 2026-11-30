# Module 12 Lab — Binary Search and Binary Search Trees

Trace the same search through a sorted array and a binary search tree (BST). Then insert a missing key and check which data structure changed. Use the supplied [C source](lab.c), [concept slides](ppt_material.md), and [lab slides](ppt_lab_material.md).

## 1. Find 7 and 8 in the array

The array has capacity 12. The active range is `arr[front..rear]`, including both endpoints. Initially it contains six keys.

| Array index | 0 | 1 | 2 | 3 | 4 | 5 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Key | 1 | 3 | 5 | 7 | 9 | 11 |

Predict the results of `linear_search(7)` and `binary_search(7)`. For the linear search, list the keys visited. For the binary search, record `low`, `high`, `mid`, and `arr[mid]` at each step. Both functions return an index into `arr` on success. Binary search requires ascending input and returns as soon as its midpoint matches.

Repeat the trace for 8. Which update makes `low > high`? Check that both searches return `-1`. Explain why a search for 0 also returns `-1` even though the unused array slots contain zeros.

## 2. Build the tree and trace its links

Start with `nodes_size == 0` and save the result of `int root = convert_bst(front, rear);`. Conversion requires strictly increasing keys and one free slot in `nodes` per key. Each recursive call takes the lower midpoint, builds both subtrees, and then allocates their parent with `new_node`. An empty range returns `-1` and uses no slot.

Draw the six nodes. Label each with **both** its key and its index in `nodes`. Write `-1` for each missing child. Check your drawing against these two observations:

- The root key is 5. It occupies node slot 5 because the root is allocated last.
- Searching for 7 visits keys 5, 9, and 7. The array searches return array index 3. `bst_search(root, 7)` returns node index 2, where `nodes[2].data == 7`.

Trace `bst_search(root, 8)` on your drawing. Mark the empty child link where the search stops. Read the keys in inorder (left subtree, node, right subtree) and compare them with the original array.

## 3. Insert at the link where the search stopped

Predict the parent, side, and new node index for `bst_add(root, 8)`. With the six-node tree above, 8 becomes the right child of 7 in slot 6. Search again in both structures. The BST now contains 8, and the active array still contains its original six keys.

Call `bst_add(root, 8)` a second time and record the returned index and `nodes_size`. A duplicate returns the existing node index without allocating a slot. When the pool is full, adding a missing key returns `-1` and leaves the links intact.

For an independent experiment, start with a fresh pool and an empty root. Keep the index returned by the **first** insertion as the root. Later successful calls return the index of the inserted or existing key.

```c
int root = bst_add(-1, 1);
int added = bst_add(root, 3);
```

Continue inserting 5, 7, 9, and 11 in that order. Count the nodes visited when searching for 11 in this tree and in the tree built by `convert_bst`. Explain how the two trees can have identical inorder traversals and different search costs.

## 4. Run and extend the tests

From the Module 12 directory, run both targets:

```sh
make -C code core student-tests
```

In PowerShell, run `./code/build.ps1 -Target core` and `./code/build.ps1 -Target student`. Each test program includes `lab.c` and runs in its own process. Within a program, the array bounds and node pool are shared across test cases. Set up the bounds for each new array fixture and reset `nodes_size` to zero when starting an independent tree experiment. Discard root and node indices from the previous experiment when resetting the pool.

Extend the [student tests](../code/tests/test_lab_student.c) with three predictions of your own. Use one for an active array range, one for a tree search path or insertion link, and one for a boundary case such as a singleton or a full pool. For each, record the input, expected index or link, and actual result. Submit the interval trace, labeled trees, search counts, test output, and one prediction you confirmed or corrected.
