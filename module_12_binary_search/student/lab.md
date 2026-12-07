# Module 12 Lab — Binary Search and Binary Search Trees

Trace the same search through a sorted array and a binary search tree (BST). Then follow the links that change when you insert a missing key and delete the root. Use the supplied [C source](lab.c), [concept slides](ppt_material.md), and [lab slides](ppt_lab_material.md).

## 1. Find 7 and 8 in the array

The array has capacity 12. The active range is `arr[front..rear]`, including both endpoints. Initially it contains six keys.

| Array index | 0 | 1 | 2 | 3 | 4 | 5 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Key | 1 | 3 | 5 | 7 | 9 | 11 |

Predict the results of `linear_search(7)` and `binary_search(7)`. For the linear search, list the keys visited. For the binary search, record `low`, `high`, `mid`, and `arr[mid]` at each step. Both functions return an index into `arr` on success. Binary search requires ascending input and returns as soon as its midpoint matches.

Repeat the trace for 8. Which update makes `low > high`? Check that both searches return `-1`. Explain why a search for 0 also returns `-1` even though the unused array slots contain zeros.

## 2. Build the tree and trace its links

Start with `nodes_size == 0` and save the result of `int root = convert_bst(front, rear);`. Conversion requires strictly increasing keys and one free slot in `nodes` per key. Each recursive call takes the lower midpoint, builds both subtrees, and then allocates their parent with `new_node`. An empty range returns `-1` and uses no slot.

Draw the six nodes. Label each with **both** its key and its index in `nodes`. Write `-1` for each missing child. Check your drawing against these observations.

- The root key is 5. It occupies node slot 5 because the root is allocated last.
- Searching for 7 visits keys 5, 9, and 7. The array searches return array index 3. The call `bst_search(&root, 7)` returns `&nodes[4].left`, the address of 9’s left child link. That link holds node index 2, and `nodes[2].data == 7`.

Trace `int *link = bst_search(&root, 8);` on your drawing. Mark the empty child link where the search stops. What is the address in `link`, and what integer does `*link` read? Keep this link for the insertion. Read the keys in inorder (left subtree, node, right subtree) and compare them with the original array.

## 3. Insert at the link where the search stopped

Before calling `bst_add(&root, 8)`, predict which field will change and which slot the new node will occupy. The call returns `void`. Read `*link` before and after the call. The same field, `nodes[2].right`, changes from `-1` to 6. Search again in both structures. Which search now finds 8?

Call `bst_add(&root, 8)` a second time and record `*link` and `nodes_size`. Why do they stay at 6 and 7? If the pool is full and the key is missing, `new_node` returns `-1`, so the insertion link stays empty.

## 4. Delete through the link to the root

Keep the tree with 8 in it and call `bst_delete(&root)` to remove 5. On your drawing, follow the right child of the root and then the left link to its inorder successor. Which value is copied into slot 5? Which link now leads directly to 8?

Check that `root` still holds 5, that `nodes[root].data` is now 7, and that `nodes[4].left` changed from 2 to 6. Six nodes are reachable. The removed node’s slot stays allocated, so `nodes_size` is still 7. Search for 5 again in both the array and the tree.

To delete by key, pass the link from `bst_search` directly to `bst_delete`. Trace `bst_delete(bst_search(&root, 5));` now that 5 is absent. What does the delete function do when its link holds `-1`?

## 5. Compare the two tree shapes

Start an independent experiment with an empty pool (`nodes_size == 0`) and a fresh root. Each insertion uses the address of the same root variable.

```c
int chain_root = -1;
bst_add(&chain_root, 1);
bst_add(&chain_root, 3);
```

Continue inserting 5, 7, 9, and 11 in that order. Count the nodes visited by `bst_search(&chain_root, 11)`. Compare that count with the path to 11 in your original six-node drawing. Explain how the two trees can have identical inorder traversals and different search costs.

## 6. Run and extend the tests

From the Module 12 directory, run the core tests, student tests, and worked example.

```sh
make -C code core student-tests demo
```

In PowerShell, run `./code/build.ps1 -Target all`. Each program includes `lab.c` and runs in its own process. Within a program, the array bounds and node pool are shared across test cases. Set up the bounds for each new array fixture. To reuse the pool for an independent tree, discard the previous roots and saved links, then reset `nodes_size` to zero.

Extend the [student tests](../code/tests/test_lab_student.c) with three predictions of your own. Use one for an active array range, one for a tree search path or insertion link, and one for a boundary case such as a singleton or a full pool. For each, record the input, expected index or link, and actual result. Submit the interval trace, labeled trees, search counts, test output, and one prediction you confirmed or corrected.
