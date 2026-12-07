# Chapter 12. Binary Search and Binary Search Trees

> Searching for 7 and searching for 8 both bring us to the key 7. What tells us to stop in each case, and where could we insert 8?

Put the six active keys `1, 3, 5, 7, 9, 11` on the board with array indices 0 through 5. Draw a separate row for the node pool and a box for the variable `root`. As students trace a search, have them point to the link where it stops, read the index stored there, and predict which field insertion or deletion will write.

Use the concept slides to establish which values can belong to each subtree. On the lab slides, pause at `int *ptr`, `&`, and `*ptr` before tracing the link writes. The slides call the allocation count `size` and the helpers `new_n` and `conv_bst`. In the lab these are `nodes_size`, `new_node`, and `convert_bst`. [Concept slides](../module_12_binary_search/student/ppt_material.md) · [Lab slides](../module_12_binary_search/student/ppt_lab_material.md) · [C source](../module_12_binary_search/student/lab.c)

## Board walkthrough

| Stage | Ask before revealing | What to look for |
| --- | --- | --- |
| Scan and halve | When only index 3 remains, could the search still succeed? | Yes. Both endpoints are included. A match on 7 returns 3 immediately. For 8, the same comparison advances `low` to 4 while `high` stays at 3. |
| Build the tree | Which key becomes the root? Which node gets allocated first? | The lower midpoint selects 5 as the root. Its left subtree needs the node holding 3 first. Postorder allocation puts 3 in slot 0 and the root in slot 5. |
| Find 7 in the tree | At key 7, which field led us here? What is stored in it? | The path visits keys 5 → 9 → 7 in slots 5 → 4 → 2. The call `bst_search(&root, 7)` returns `&nodes[4].left`. This field holds 2. The same key is at `arr[3]`. |
| Find 8 in the tree | At key 7, where can 8 still belong? | The left turn at 9 sets an upper bound. The right turn at 7 leaves the interval between 7 and 9. Save `int *link = bst_search(&root, 8);`. Now `link == &nodes[2].right` and `*link == -1`. |
| Insert and repeat | What will we read through the saved address after each insertion? | The first `bst_add(&root, 8)` sets `*link` to 6 and raises `nodes_size` to 7. The second call finds 8 and returns without allocating. The array still has six keys and both array searches still miss 8. |

For construction, use a strictly increasing range and check that the pool has one free slot per key. Keep the root index returned by `convert_bst(front, rear)`. On the pointer slide, have a student move a marker for `ptr` from `&root` to successive child fields. Moving the marker selects a field. Writing through `*ptr` changes the index stored in that field.

## Delete the root, then compare tree shapes

Keep 8 in the tree for `bst_delete(&root)`. Ask students to point to `next` as it follows the right link from 5 to 9, then the left link from 9 to 7. Copy 7 into root slot 5. Before removing the old 7, ask, “Which field must change so we can still reach 8?” The call `bst_delete(next)` changes `nodes[4].left` from 2 to 6. Trace the six reachable nodes and compare that count with the seven allocated slots. A second attempt to remove key 5 with `bst_delete(bst_search(&root, 5))` reaches an empty link. The array still holds 5 at index 2.

For the other deletion cases on the concept slide, use a fresh copy of the original six-node drawing for each. Removing leaf 3 sets `nodes[1].right` to `-1`. Removing one-child node 1 sets `nodes[5].left` to 0, the slot holding 3. Ask which variable receives the child index when the removed node is the root.

For the shape comparison, return to the original six-node drawing. In a fresh pool, set `int chain_root = -1;` and pass `&chain_root` to `bst_add` for each of the six keys in ascending order. The first insertion writes 0 into `chain_root`. Have students read both trees in inorder, then count the nodes visited when searching for 11. The converted tree visits 5 → 9 → 11. The chain visits all six keys. Their edge heights are 2 and 5. Ask which property explains the sorted inorder sequence and which explains the visit counts.

## Time and assessment

| Contact activity | Minutes |
| --- | ---: |
| Linear scan and inclusive binary search | 45 |
| Build the indexed BST, search it, and insert 8 twice | 60 |
| Delete the root through its link and compare the two six-key tree shapes | 35 |
| Run student cases and assemble one submission | 40 |
| **Total** | **180** |

From the Module 12 directory, run `make -C code core student-tests demo`. Use the demo to check the link writes during insertion and deletion. The lab asks for three original tests covering an active array range, a tree path or insertion link, and a boundary condition. Assess the traces, test output, and one prediction confirmed or revised. A labeled node table can convey the same evidence as a drawing. [Lesson plan](../module_12_binary_search/instructor/lesson_plan.md) · [Lab handout](../module_12_binary_search/student/lab.md) · [Answer key](../module_12_binary_search/instructor/answer_key.md) · [Evidence record](../module_12_binary_search/student/evidence_template.md) · [Rubric](../module_12_binary_search/student/rubric.md)

Close by asking what would keep the path to 11 short if keys continued to arrive in increasing order. Carry that question into [Chapter 13 on left-leaning red–black trees](../module_13_llrb/README.md).
