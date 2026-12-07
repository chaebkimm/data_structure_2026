# Module 12 Class Workbook — Binary Search and Binary Search Trees

Name ____________________    Date ____________________

Use this worksheet with the [lab handout](lab.md) and [C source](lab.c). Keep your first predictions so you can compare them with what you observe.

## 1. Trace the same lookup in two ways

The active array is `arr[0..5] = {1, 3, 5, 7, 9, 11}`. Both bounds are inclusive. Before tracing, predict the returned array index for 7 and for 8.

| Target | Predicted index | Keys visited by linear search | Returned index |
| ---: | --- | --- | --- |
| 7 | | | |
| 8 | | | |

For binary search, use one row per midpoint comparison. In the last column, write the returned index or the new bounds.

| Target | `low` | `high` | `mid` | `arr[mid]` | Result or next range |
| ---: | --- | --- | --- | --- | --- |
| 7 | | | | | |
| 7 | | | | | |
| 7 | | | | | |
| 8 | | | | | |
| 8 | | | | | |
| 8 | | | | | |

Which update ends the search for 8? __________ Why does searching for 0 miss even though the unused slots contain zeros? ____________________

## 2. Build the tree from the array

Start with an empty node pool. Trace `root = convert_bst(front, rear)`. Fill the table in allocation order. Each child entry holds a node index or `-1`. Draw the links from the table and label each node with its index and key.

| Node index | Key | Left child index | Right child index |
| ---: | --- | --- | --- |
| 0 | | | |
| 1 | | | |
| 2 | | | |
| 3 | | | |
| 4 | | | |
| 5 | | | |

Root index __________    Root key __________    Keys in inorder ____________________

Trace `int *link = bst_search(&root, target);` for each target. Write the address as a C expression such as `&root` or `&nodes[i].left`, using the actual slot and side. Read the integer stored there with `*link`.

| Target | BST path (keys) | Address in `link` | Value of `*link` | Array search result |
| ---: | --- | --- | --- | --- |
| 7 | | | | |
| 8 | | | | |

Mark the empty child link where the search for 8 stops. For 7, which table does each index refer to? ____________________

## 3. Insert 8 at the saved link

Use the tree from part 2 and save `int *link = bst_search(&root, 8);`. Predict 8's parent key __________, child side __________, and new node index __________. Keep `link` while you trace both insertions. Each call to `bst_add` returns `void`.

| When to check | `*link` | `nodes_size` | `binary_search(8)` |
| --- | --- | --- | --- |
| Before insertion | | | |
| After `bst_add(&root, 8)` | | | |
| After `bst_add(&root, 8)` again | | | |

Add 8 to your drawing. Which keys does a new search for 8 visit? ____________________ Why does the second insertion use no additional slot? ____________________

## 4. Delete the root through its link

Keep the tree with 8 in it. Trace `bst_delete(&root)` to remove 5. Follow the right link and then the left links to the inorder successor. On your drawing, mark the value copied to the root and the link that takes the successor's right child.

Successor key __________    Original node index __________    Child field that leads to the successor before deletion __________

| When to check | `root` (index) | `nodes[root].data` (key) | Index stored in that child field | Reachable nodes | `nodes_size` |
| --- | --- | --- | --- | --- | --- |
| Before deletion | | | | | |
| After deletion | | | | | |

After deletion, what do `binary_search(5)` and `*bst_search(&root, 5)` each give? ____________________ What happens if you call `bst_delete(bst_search(&root, 5));` now? ____________________

## 5. Compare two tree shapes

Start a fresh pool and set `int chain_root = -1;`. Use `bst_add(&chain_root, key)` to insert 1, 3, 5, 7, 9, and 11 in order. Draw the tree and compare it with the original six-node tree from part 2.

| Construction | Inorder keys | Keys visited when searching for 11 | Number visited |
| --- | --- | --- | ---: |
| Midpoint conversion | | | |
| Increasing insertions | | | |

Which feature of the drawings explains the difference in search costs? ____________________

## 6. Test three predictions of your own

Extend the [student tests](../code/tests/test_lab_student.c). Discard previous roots and saved links before resetting the pool for an independent tree. For array tests, set both active bounds. Record an array index for an array search. For a tree search or insertion, name the link and give the value stored in it.

| Test | Input and starting state | Predicted index or link | Actual result |
| --- | --- | --- | --- |
| Active array range | | | |
| BST search path or insertion link | | | |
| Boundary case | | | |

Run the core tests, student tests, and demo using the commands in the [handout](lab.md). Check your insertion and deletion traces against the demo. Attach the test output and your labeled drawings. Choose one prediction you confirmed or corrected and identify the comparison, bound, or child link that explains the result.

Prediction ____________________    Evidence ____________________
