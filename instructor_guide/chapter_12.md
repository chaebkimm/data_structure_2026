# Chapter 12. Binary Search and Binary Search Trees

> Searching for 7 and searching for 8 both bring us to the key 7. What tells us to stop in each case, and where could we insert 8?

Put the six active keys `1, 3, 5, 7, 9, 11` on the board with array indices 0 through 5. Keep this row visible when drawing the tree. By the end of class, students should be able to explain why the same comparisons lead to an array position or a node position, how an unsuccessful search locates an insertion site, and why tree shape affects the cost of reaching it.

Use the [concept slides](../module_12_binary_search/student/ppt_material.md) for the ordering rule and deletion cases, and the [lab slides](../module_12_binary_search/student/ppt_lab_material.md) for the six functions in the [C source](../module_12_binary_search/student/lab.c). The [lesson plan](../module_12_binary_search/instructor/lesson_plan.md) gives the activities and the [answer key](../module_12_binary_search/instructor/answer_key.md) gives the completed traces.

## Board walkthrough

| Stage | Ask before revealing | What to look for |
| --- | --- | --- |
| Scan and halve | When only index 3 remains, could the search still succeed? | Yes. Both endpoints are included. A match on 7 returns 3 immediately. For 8, the same comparison advances `low` to 4 while `high` stays at 3. |
| Build the tree | Which key becomes the root? Which node gets allocated first? | The lower midpoint selects 5 as the root. Its left subtree needs the node holding 3 first. Postorder allocation puts 3 in slot 0 and the root in slot 5. |
| Follow child links | How do two different successful return values both identify 7? | Have students read `arr[3]` and `nodes[2].data` aloud. The BST path visits keys 5 → 9 → 7, following node indices 5 → 4 → 2. |
| Insert and repeat | At which link did the search for 8 stop? What changes on the second insertion? | The first call links `nodes[2].right` to slot 6. The second returns 6 with `nodes_size` still 7. The original array search continues to miss 8. |

For construction, use a strictly increasing range and check that the pool has one free slot per key. In the empty-tree insertion experiment, save the first returned index as the root. For later insertions the return value identifies the inserted or existing node. Ask students who lose access to an earlier key to show which index they passed to the next search.

## Shape and deletion on the board

Keep the drawing of the original six-node tree. In a fresh pool, insert the same six keys in increasing order. Have students read both trees in inorder, then count one visit per node inspected while searching for 11. The converted tree visits 5 → 9 → 11. The chain visits all six keys. Their edge heights are 2 and 5. Ask which property guarantees sorted inorder output and which property bounds the number of visits.

For the concept slide on deletion, start each case from the original six-node drawing. Have students mark the single parent link to clear for leaf 3, the link to redirect for one-child node 1, and the successor to copy for two-child root 5. For the last case, ask where the original 7 must be removed. If the root itself has zero or one child, have students identify the new root index. Deletion is discussed on the board. The C lab assesses search, construction, and insertion.

## Time and assessment

| Contact activity | Minutes |
| --- | ---: |
| Linear scan and inclusive binary search | 45 |
| Build the indexed BST, search it, and insert 8 twice | 60 |
| Compare tree shapes and discuss deletion on paper | 35 |
| Run student cases and assemble one submission | 40 |
| **Total** | **180** |

From the Module 12 directory, run `make -C code core student-tests`. The [lab](../module_12_binary_search/student/lab.md) asks students to add three original cases covering an active array range, a tree path or insertion link, and a boundary condition. Use the [evidence record](../module_12_binary_search/student/evidence_template.md) and [rubric](../module_12_binary_search/student/rubric.md) to assess their traces, test output, and one prediction confirmed or revised. A labeled node table can convey the same evidence as a drawing.

Close by asking what would keep the path to 11 short if keys continued to arrive in increasing order. Carry that question into [Chapter 13 on left-leaning red–black trees](../module_13_llrb/README.md).
