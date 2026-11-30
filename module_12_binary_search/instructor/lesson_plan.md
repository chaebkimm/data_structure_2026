# Module 12 Instructor Plan — Binary Search and Binary Search Trees

Arrange six numbered cards in the order 1, 3, 5, 7, 9, 11. Ask, “When you turn over the middle card, what lets you rule out several other positions?” Keep the same keys on the board as students move from array positions to tree links.

## Before class

From the Module 12 directory, run `make -C code core student-tests`. Prepare a second row with twelve blank node slots and space for each slot's key, left child index, and right child index. Keep this row separate from the six indexed array cards. Open the [concept slides](../student/ppt_material.md), [lab slides](../student/ppt_lab_material.md), and [C source](../student/lab.c). Students record predictions in the [workbook](../student/class_material.md) before checking them against the [lab](../student/lab.md). The textbook is available in [English](../student/textbook.md) and [Korean](../student/textbook_korean.md).

## 180-minute schedule

| Minutes elapsed | Duration | Activity | Workbook evidence |
| --- | ---: | --- | --- |
| 0–45 | 45 min | Trace linear and binary searches on the active array | Array visits, inclusive intervals, miss for 0 |
| 45–105 | 60 min | Build the BST and trace search and insertion | Labeled nodes, child links, return indices, node counts |
| 105–140 | 35 min | Compare two shapes and discuss deletion | Inorder traversals and search counts for 11 |
| 140–180 | 40 min | Write and run original tests, then assemble one submission | Predictions, output, explanation of one result |

### 0–45 minutes · What can one comparison eliminate?

- **0–10.** Mark `front = 0` and `rear = 5`. Ask students to point to each card visited by `linear_search(7)` and `linear_search(8)`. Count four visits for the hit and six for the miss. Ask why an unused slot containing 0 cannot satisfy a search.
- **10–28.** Use the binary-search code slide. Before each reveal, have students name the inclusive bounds and the lower midpoint. Searching for 7 reads 5, 9, 7 and returns array index 3. At each unequal comparison, ask which candidate indices remain.
- **28–40.** Have pairs trace 8. At bounds `[3, 3]` they must still inspect one value. Reading 7 moves `low` to 4 with `high` at 3, ending the search. Ask students to identify the statement that makes each interval shorter.
- **40–45.** Give students a five-minute individual pause before group discussion. Ask them to write which range remains after probing 9 for target 8, which comparison empties it, and why no padding zero can be returned. Keep the initial answers for their final reflection.

### 45–105 minutes · Where do the children go?

- **45–65.** Ask the class to choose the root key from each range before assigning any node indices. Start with `nodes_size == 0`. Give one pair the left subtree and another pair the right. Have the left pair fill the pool first, then the right pair. Each pair allocates children before their parent. The node keys in slot order are 3, 1, 7, 11, 9, 5. Ask why the caller must keep the returned root index 5. Check the distinct-key and free-space requirements for conversion.
- **65–82.** Start both searches at that root. For 7 and 8, visit keys 5, 9, 7. Ask students to point to the value 7 in each row on the board. Its array index is 3 and its node index is 2. The search for 8 ends at the empty right link of node 2. Read the six keys in inorder and ask which rule holds throughout each left and right subtree.
- **82–105.** Predict the change made by `bst_add(root, 8)`. Add node 6, set `nodes[2].right` to 6, and search from the original root again. The tree search finds 8 while the array search still misses. Repeat the insertion and check that it returns 6 with seven occupied slots. Ask what would happen to a missing key if the pool were full and which saved index starts the next lookup.

### 105–140 minutes · How much does the shape matter?

- **105–125.** Start a new tree with an empty pool. Keep the first insertion's returned index as its root and insert the six original keys in ascending order. Put its drawing beside the original six-node conversion. Have students count the nodes visited when searching for 11. They visit 5, 9, 11 in the converted tree and all six keys in the chain. The edge heights are 2 and 5. Ask how both trees produce the same inorder list and why the worst search can visit `h + 1` nodes.
- **125–140.** Use the deletion concept slide and three independent copies of the original six-node drawing. Ask which link changes if a leaf (3) is removed, then if a one-child node (1) is removed. Finally delete root key 5 by copying successor key 7 and removing its original node. Ask students to locate the successor before revealing the new root key. This is an oral or board exercise.

### 140–180 minutes · What evidence checks each prediction?

- **140–150.** Students draft one new case for an active array range, one for a tree search path or insertion link, and one for a boundary such as a singleton or full pool. Ask each student to write an expected index, link, or count before opening the [student test file](../code/tests/test_lab_student.c).
- **150–170.** Students add their three checks and run `make -C code core student-tests` from the module directory. When a case depends on an earlier case, ask which globals it inherits. Set both active bounds for a new array fixture. Reset the pool for an independent tree and discard the old indices. Keep the actual output and investigate any mismatch against the recorded prediction.
- **170–180.** Use the [evidence record](../student/evidence_template.md) to collect one submission. Students include the workbook traces, labeled trees or equivalent descriptions, insertion results, three original checks with test output, and one prediction confirmed or revised using a specific observation. Use the [rubric](../student/rubric.md) and [answer key](answer_key.md) to assess it. Close by asking why an array midpoint shortens the remaining interval while a child link can lead into a chain.
