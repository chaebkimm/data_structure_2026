# Module 12 diagrams — Binary search and binary search trees

Use these diagrams to check predictions in the [lab](../student/lab.md). Array indices refer to `arr`. Node slots and child links refer to `nodes`.

## Which array positions survive a comparison?

Each bracketed row shows the inclusive range that remains before a comparison. Arrows mark the midpoint. Targets 7 and 8 follow the same path until the final comparison.

```text
Array index       0   1   2   3   4   5
Keys              1   3   5   7   9  11
                [ 1   3   5   7   9  11 ]
                          ↑
                            [ 7   9  11 ]
                                  ↑
                            [ 7 ]
                              ↑
```

| Step | Inclusive bounds | Midpoint index and key | Decision |
| --- | --- | --- | --- |
| 1 | `[0, 5]` | 2 holds 5 | Both targets are larger. Set `low = 3`. |
| 2 | `[3, 5]` | 4 holds 9 | Both targets are smaller. Set `high = 3`. |
| 3 | `[3, 3]` | 3 holds 7 | Target 7 matches. Return array index 3. For 8, set `low = 4`. The range `[4, 3]` is empty, so return `-1`. |

A linear scan reads 1, 3, 5, 7 for the hit and all six keys for the miss. Both search methods stop within the active range. The six unused slots containing zeros lie beyond `rear = 5`, so a search for 0 also misses.

## How do six array entries become six linked nodes?

The drawing labels every node with its key and its slot in the pool. Conversion starts with an empty pool, takes the lower midpoint of each range, and allocates both subtrees before their parent.

```text
                       5 (slot 5)
                     /            \
              1 (slot 1)         9 (slot 4)
                    \            /         \
                 3 (slot 0)  7 (slot 2)   11 (slot 3)
```

| Node slot in allocation order | Key | Left child slot | Right child slot |
| ---: | ---: | ---: | ---: |
| 0 | 3 | -1 | -1 |
| 1 | 1 | -1 | 0 |
| 2 | 7 | -1 | -1 |
| 3 | 11 | -1 | -1 |
| 4 | 9 | 2 | 3 |
| 5 | 5 | 1 | 4 |

The root is allocated last, in slot 5. Starting there, `bst_search(&root, 7)` goes right to 9, then left to 7. It returns the address of that last link, `&nodes[4].left`. The link holds node index 2. The same key occupies array index 3. Reading the tree in inorder gives 1, 3, 5, 7, 9, 11.

## Where does 8 attach?

Searching for 8 also visits 5, 9, 7. At 7, the next move is right. Save `int *link = bst_search(&root, 8);`. Its value is `&nodes[2].right`.

```text
Before   7 (slot 2) ──right──► -1
After    7 (slot 2) ──right──► 8 (slot 6)
                              left = -1, right = -1
```

The first call to `bst_add(&root, 8)` changes `*link` from `-1` to 6 and increases `nodes_size` from 6 to 7. The second call finds 8 at that same link, so `*link` stays 6 and `nodes_size` stays 7. The array search still returns `-1`.

## How many nodes does a lookup for 11 visit?

Start each construction with a fresh pool and the six original keys. Arrows show the search path taken from the root to 11.

```text
Midpoint conversion     5 ──right──► 9 ──right──► 11
Ascending insertion     1 ──right──► 3 ──right──► 5 ──right──► 7 ──right──► 9 ──right──► 11
```

Midpoint conversion produces the branching tree above. Its height is two edges and a search for 11 visits three nodes. Inserting the keys in ascending order into an empty BST produces a rightward chain. Its height is five edges and the same search visits six nodes. Both trees have the same inorder sequence.

## Which link changes when a node is deleted?

The first two rows each start from the original six-node tree. The last row follows the lab after inserting 8.

| Delete | Before | After | Explanation |
| --- | --- | --- | --- |
| Leaf 3 | `1 → right → 3` | `1 → right → empty` | Clear the right link of the parent in slot 1. |
| One-child node 1 | `5 → left → 1 → right → 3` | `5 → left → 3` | Set the root's left link to slot 0, where the surviving child 3 lives. |
| Two-child root 5, after adding 8 | `5 → right → 9 → left → 7 → right → 8` | `7 → right → 9 → left → 8` | `bst_delete(&root)` copies successor key 7 into root slot 5. It then changes `nodes[4].left` from 2 to 6 to keep 8 in the tree. |

In the last row the root keeps its original left subtree, and 9 retains its right child 11. Six nodes are reachable. Slot 2 stays allocated, so `nodes_size` is still 7. Searching for 5 in the tree now ends at an empty link. Searching the array still finds 5 at index 2.
