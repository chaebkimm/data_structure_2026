# Module 12 Answer Key — Binary Search and Binary Search Trees

Use this key with the [workbook](../student/class_material.md) and [lab handout](../student/lab.md). Start with the six keys in the [supplied C source](../student/lab.c). Count one visit each time a search inspects a stored key.

## 1. Find 7 and 8 in the array

The active range is `arr[0..5] = {1, 3, 5, 7, 9, 11}`.

| Target | Linear search visits | Visits | Returned array index |
| ---: | --- | ---: | ---: |
| 7 | 1, 3, 5, 7 | 4 | 3 |
| 8 | 1, 3, 5, 7, 9, 11 | 6 | -1 |

Binary search keeps both endpoints in the candidate range. When the middle key is smaller than the target, discard the range from `low` through `mid`. When it is larger, discard `mid` through `high`. Equality returns `mid` immediately.

| Target | `low` | `high` | `mid` | `arr[mid]` | Result or next range |
| ---: | ---: | ---: | ---: | ---: | --- |
| 7 | 0 | 5 | 2 | 5 | `low = 3`, continue in `[3,5]` |
| 7 | 3 | 5 | 4 | 9 | `high = 3`, continue in `[3,3]` |
| 7 | 3 | 3 | 3 | 7 | Return array index 3 |
| 8 | 0 | 5 | 2 | 5 | `low = 3`, continue in `[3,5]` |
| 8 | 3 | 5 | 4 | 9 | `high = 3`, continue in `[3,3]` |
| 8 | 3 | 3 | 3 | 7 | `low = 4`, so `low > high` and the search returns `-1` |

Both binary searches visit three keys. Searching for 0 also returns `-1` in both array searches. The zero-filled slots begin at array index 6, past `rear`.

## 2. Build the tree and follow its links

Conversion assumes strictly increasing keys and six free slots for this range. Begin with `nodes_size == 0`. The lower midpoint of `[0,5]` is index 2, holding key 5. The function builds the left subtree, then the right subtree, and finally allocates the parent. An empty range returns `-1` and uses no slot.

| Node index (allocation order) | Key | Left child index | Right child index |
| ---: | ---: | ---: | ---: |
| 0 | 3 | -1 | -1 |
| 1 | 1 | -1 | 0 |
| 2 | 7 | -1 | -1 |
| 3 | 11 | -1 | -1 |
| 4 | 9 | 2 | 3 |
| 5 | 5 | 1 | 4 |

The returned root index is 5 and `nodes_size == 6`. Reading left subtree, node, right subtree gives the inorder keys **1, 3, 5, 7, 9, 11**.

| Target | BST keys visited | Node indices visited | BST return | Array return |
| ---: | --- | --- | ---: | ---: |
| 7 | 5 → 9 → 7 | 5 → 4 → 2 | 2 | 3 |
| 8 | 5 → 9 → 7 | 5 → 4 → 2 | -1 | -1 |

The path goes right at 5 and left at 9. A search for 7 stops on equality. The same key is at `arr[3]` and `nodes[2].data`. For 8, the comparison at 7 takes its right child, `nodes[2].right == -1`. The search ends there after three key visits.

## 3. Insert 8 and compare shapes

Keep `root == 5` throughout this experiment. The first insertion follows the unsuccessful search for 8, remembers node 2 as the parent, and allocates slot 6.

| Call in order | Return | Evidence after the call |
| --- | ---: | --- |
| `bst_add(root, 8)` | 6 | `nodes[2].right == 6`. Slot 6 holds key 8 and two empty links. Seven slots are in use. |
| `bst_search(root, 8)` | 6 | Visits keys 5 → 9 → 7 → 8 in slots 5 → 4 → 2 → 6. |
| `binary_search(8)` | -1 | The active array still holds 1, 3, 5, 7, 9, 11. |
| `bst_add(root, 8)` again | 6 | Equality at slot 6 returns before allocation. Seven slots remain in use. |

For the shape comparison, use the original six-node tree and a separate tree in a fresh pool. For the second tree, save `bst_add(-1, 1)` as the root index, 0. Insert 3, 5, 7, 9, and 11 through that root. Each new maximum becomes the previous maximum's right child.

| Construction | Inorder keys | Keys visited for 11 | Node indices visited | Visits | Height in edges |
| --- | --- | --- | --- | ---: | ---: |
| Midpoint conversion | 1, 3, 5, 7, 9, 11 | 5 → 9 → 11 | 5 → 4 → 3 | 3 | 2 |
| Increasing insertions | 1, 3, 5, 7, 9, 11 | 1 → 3 → 5 → 7 → 9 → 11 | 0 → 1 → 2 → 3 → 4 → 5 | 6 | 5 |

Inorder follows the ordering rule in both trees. Searching for 11 follows two edges in the converted tree and five edges in the chain. For a nonempty tree of edge height `h`, a search visits at most `h + 1` nodes.

## Concept discussion — deletion

For each deletion case in the [concept slides](../student/ppt_material.md), use a fresh drawing of the six-node tree from the [textbook](../student/textbook.md). These examples are for discussion. The executable lab covers construction, search, and insertion.

| Case | Change to the drawing |
| --- | --- |
| Remove leaf 3 (slot 0) | Set the right link of key 1 in slot 1 to `-1`. Key 1 becomes a leaf. |
| Remove key 1 (slot 1), with one child | Set the left link of root 5 in slot 5 to slot 0. Key 3 becomes the root's left child. |
| Remove root key 5 (slot 5), with two children | Follow 5 → 9 → 7 to the smallest key in the right subtree. Copy key 7 into slot 5, then clear the left link of key 9 in slot 4. The root stays in slot 5, with key 7. |

The successor has no left child. If it has a right child, that child takes its place when the original successor link is removed. For a root with one child, the child becomes the new root. Deleting the sole root gives root index `-1`.

## 4. Three original checks and grading

The following are possible instructor examples. Accept other fixtures that establish the same three kinds of behavior. Set the array bounds explicitly for an array fixture. When starting an independent tree, reset `nodes_size` to zero and discard every root and node index from the previous tree.

| Test group | Starting state and calls | Predictions to check |
| --- | --- | --- |
| Active array range | Use the original array with `front = 2`, `rear = 4`. Search for 5 and then 3 with both array functions. | Both functions return array index 2 for 5 and `-1` for 3. Key 3 is present only outside the active range. |
| Insertion link | In a fresh pool, insert 10 as root, then 4 and 12 through that root. Add 6. | The search goes left at 10 and right at 4. The new key occupies slot 3, `nodes[1].right == 3`, and lookup returns 3. |
| Full pool | In a fresh pool insert keys 1 through 12 in order, saving the first root. Call `bst_add(root, 13)`, then `bst_add(root, 8)`. | The new key returns `-1`, `nodes[11].right` stays `-1`, and the count stays 12. The duplicate returns its existing slot 7 with the same count. |

From the Module 12 directory run `make -C code core student-tests`. The two executables print these success lines when their checks pass.

```text
PASS: core array search, BST construction, lookup, insertion, and pool checks
Module 12 student BST checks passed.
```

Use the [100-point rubric](../student/rubric.md) and [evidence record](../student/evidence_template.md).

| Evidence | Points |
| --- | ---: |
| Array visits, inclusive midpoint traces, empty interval, and inactive zeros | 20 |
| Construction order, labeled child links, search paths, and return-index meanings | 25 |
| Three original checks with fixtures, predictions, observations, commands, and output | 20 |
| Insertion link and result, retained root, array miss, duplicate result and count | 25 |
| Both shapes, inorder sequences, visit counts, and a prediction explained using evidence | 10 |

For example, a student who expected 7 at slot 3 in both searches can use the allocation table to show why the BST returns 2. Credit reasoning shown in a drawing, table, labeled text, or oral explanation, including correct traces when a test fails.
