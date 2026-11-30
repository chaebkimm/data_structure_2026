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

| Target | BST search path (keys) | Returned node index | Returned array index |
| ---: | --- | --- | --- |
| 7 | | | |
| 8 | | | |

Mark the empty child where the search for 8 stops. Why do the successful searches for 7 return different indices? ____________________

## 3. Insert 8, then compare two tree shapes

Use the tree from part 2. Predict 8's parent key __________, child side __________, and new node index __________. Add 8 to your drawing, then check it against the calls below.

| Call, in order | Returned index | What to record |
| --- | --- | --- |
| `bst_add(root, 8)` | | Parent's updated child index _____ |
| `bst_search(root, 8)` | | Keys visited ____________________ |
| `binary_search(8)` | | Active array ____________________ |
| `bst_add(root, 8)` again | | Node count after the second call _____ |

Start a fresh pool for a separate tree. Insert 1, 3, 5, 7, 9, and 11 in order, keeping the first returned index as the root. Draw this tree. Compare it with the original six-node tree from part 2.

| Construction | Inorder keys | Keys visited when searching for 11 | Number visited |
| --- | --- | --- | ---: |
| Midpoint conversion | | | |
| Increasing insertions | | | |

Which feature of the drawings explains the difference in search costs? ____________________

## 4. Test three predictions of your own

Extend the [student tests](../code/tests/test_lab_student.c). For each independent tree, start with a fresh pool and discard earlier node indices. For array tests, set both active bounds. Record whether the returned index refers to an array slot or a node slot.

| Test | Input and starting state | Predicted index or link | Actual result |
| --- | --- | --- | --- |
| Active array range | | | |
| BST search path or insertion link | | | |
| Boundary case | | | |

Run the core and student tests using the commands in the [handout](lab.md). Attach their output and your labeled drawings. Choose one prediction you confirmed or corrected and identify the comparison, bound, or child link that explains the result.

Prediction ____________________    Evidence ____________________
