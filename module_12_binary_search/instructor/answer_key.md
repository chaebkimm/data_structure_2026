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

| Target | BST keys visited | Node indices visited | Address returned by `bst_search(&root, target)` | Index stored there | Array search result |
| ---: | --- | --- | --- | ---: | ---: |
| 7 | 5 → 9 → 7 | 5 → 4 → 2 | `&nodes[4].left` | 2 | 3 |
| 8 | 5 → 9 → 7 | 5 → 4 → 2 | `&nodes[2].right` | -1 | -1 |

The path goes right at 5 and left at 9. The left link of 9 holds the index of the node containing 7. The same key is at `arr[3]` and `nodes[2].data`. For 8, the comparison at 7 selects its empty right link. Both tree searches inspect three keys.

## 3. Insert 8 at the saved link

Save `int *link = bst_search(&root, 8);`. The pointer `link` holds `&nodes[2].right` throughout both insertions. Each call to `bst_add(&root, 8)` returns `void`. Read `*link` to see the result.

| When to check | `*link` | `nodes_size` | `binary_search(8)` |
| --- | ---: | ---: | ---: |
| Before insertion | -1 | 6 | -1 |
| After the first insertion | 6 | 7 | -1 |
| After the second insertion | 6 | 7 | -1 |

The first insertion attaches 8 as the right child of 7. Slot 6 holds key 8 and two empty child links. A new search visits 5 → 9 → 7 → 8 in slots 5 → 4 → 2 → 6. On the second insertion, `bst_search` returns the same link and its stored index is already 6, so `bst_add` returns before allocating. Neither insertion writes to the array.

## 4. Delete through the link to the root

Keep the tree with 8 in it and call `bst_delete(&root)`. The root has two children. Starting at `&nodes[5].right`, the successor search reaches 9 in slot 4, then follows `&nodes[4].left` to 7 in slot 2. That node has no left child. Copy its key 7 into root slot 5. The call `bst_delete(next)` then writes the successor’s right child index, 6, into `nodes[4].left`. Key 8 is now the left child of 9.

| When to check | `root` | `nodes[root].data` | `nodes[4].left` | Reachable nodes | `nodes_size` |
| --- | ---: | ---: | ---: | ---: | ---: |
| Before deletion | 5 | 5 | 2 | 7 | 7 |
| After deletion | 5 | 7 | 6 | 6 | 7 |

Slot 2 stays allocated after it leaves the tree. Reading the remaining tree in inorder gives **1, 3, 7, 8, 9, 11**. Both array searches still find 5 at index 2. In the tree, a search for 5 visits 7 → 1 → 3 and returns `&nodes[0].right`, which holds `-1`. Calling `bst_delete(bst_search(&root, 5))` now reaches the empty-link check and returns immediately.

For the other deletion cases in the [concept slides](../student/ppt_material.md), start each case from the original six-node drawing.

| Case | Link written by `bst_delete` |
| --- | --- |
| Delete leaf 3 in slot 0 | `nodes[1].right` changes from 0 to `-1`. Key 1 becomes a leaf. |
| Delete key 1 in slot 1, with one child | `nodes[5].left` changes from 1 to 0. Key 3 becomes the root’s left child. |

The same rule handles a root with at most one child. Writing its surviving child index through `&root` makes that child the new root. Deleting the sole root writes `-1`.

## 5. Compare the two tree shapes

Use the original six-node drawing for the converted tree. For the second tree, start with a fresh pool and `int chain_root = -1;`. The first call, `bst_add(&chain_root, 1)`, writes slot index 0 into `chain_root`. Pass `&chain_root` again to insert 3, 5, 7, 9, and 11. Each new maximum becomes the previous maximum's right child.

| Construction | Inorder keys | Keys visited for 11 | Node indices visited | Visits | Height in edges |
| --- | --- | --- | --- | ---: | ---: |
| Midpoint conversion | 1, 3, 5, 7, 9, 11 | 5 → 9 → 11 | 5 → 4 → 3 | 3 | 2 |
| Increasing insertions | 1, 3, 5, 7, 9, 11 | 1 → 3 → 5 → 7 → 9 → 11 | 0 → 1 → 2 → 3 → 4 → 5 | 6 | 5 |

Inorder follows the ordering rule in both trees. Searching for 11 follows two edges in the converted tree and five edges in the chain. For a nonempty tree of edge height `h`, a search visits at most `h + 1` nodes.

## 6. Three original checks and grading

The following are possible instructor examples. Accept other fixtures that establish the same three kinds of behavior. Set both bounds for each array fixture. For each independent tree, discard old roots and saved links, set `nodes_size = 0`, and start with `int root = -1;`.

| Test group | Starting state and calls | Predictions to check |
| --- | --- | --- |
| Active array range | Use the original array with `front = 2`, `rear = 4`. Search for 5 and then 3 with both array functions. | Both functions return array index 2 for 5 and `-1` for 3. Key 3 is present only outside the active range. |
| Insertion link | Insert 10, 4, and 12 through `&root`. Save `int *link = bst_search(&root, 6);`, then call `bst_add(&root, 6)`. | The search goes left at 10 and right at 4. It returns `&nodes[1].right`. Insertion changes `*link` from `-1` to 3 and stores key 6 in slot 3. |
| Full pool | Insert keys 1 through 12 in order through `&root`. Call `bst_add(&root, 13)`, then `bst_add(&root, 8)`. | Searching for 13 still returns `&nodes[11].right`, which holds `-1`. Searching for 8 still returns `&nodes[6].right`, which holds 7. Both calls leave `nodes_size == 12`. |

From the Module 12 directory run `make -C code core student-tests demo`. The two test programs print these success lines. The demo then shows the link changes for inserting 8 and deleting root key 5.

```text
PASS: core array search, BST construction, lookup, insertion, deletion, and pool checks
Module 12 student BST checks passed.
```

Use the [100-point rubric](../student/rubric.md) and [evidence record](../student/evidence_template.md).

| Evidence | Points |
| --- | ---: |
| Array visits, inclusive midpoint traces, empty interval, and inactive zeros | 20 |
| Construction order, labeled child links, search paths, returned link addresses and stored indices | 25 |
| Three original checks with fixtures, predictions, observations, commands, and output | 20 |
| First and repeated insertion, successor copy and reattachment of 8, reachable and allocated counts, and array checks | 25 |
| Both shapes, inorder sequences, visit counts, and a prediction explained using evidence | 10 |

For example, a student who predicted slot 3 for both searches can use the allocation table to explain why 7 is at array index 3 and the link returned by tree search holds node index 2. Credit reasoning shown in a drawing, table, labeled text, or oral explanation, including correct traces when a test fails.
