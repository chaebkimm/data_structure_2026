# Module 12 Instructor Plan — Binary Search and Binary Search Trees

Arrange six numbered cards in the order 1, 3, 5, 7, 9, 11. Ask, “When you turn over the middle card, what lets you rule out several other positions?” Keep the same keys on the board as students move from array positions to tree links.

## Before class

From the Module 12 directory, run `make -C code core student-tests demo`. Prepare twelve node slots with a key and two child indices in each. Draw a separate box for the root index and use a movable marker for the link address held in `ptr`. Keep the six indexed array cards visible. Open the [concept slides](../student/ppt_material.md), [lab slides](../student/ppt_lab_material.md), and [C source](../student/lab.c). Students record predictions in the [workbook](../student/class_material.md) before checking them against the [lab](../student/lab.md). The textbook is available in [English](../student/textbook.md) and [Korean](../student/textbook_korean.md).

## 180-minute schedule

| Minutes elapsed | Duration | Activity | Workbook evidence |
| --- | ---: | --- | --- |
| 0–45 | 45 min | Trace linear and binary searches on the active array | Array visits, inclusive intervals, miss for 0 |
| 45–105 | 60 min | Build the BST, search for 7 and 8, then insert 8 twice | Node table, returned link addresses, stored indices, allocation counts |
| 105–140 | 35 min | Delete the root, then compare two six-key trees | Successor and changed link, reachable and allocated counts, inorder keys and visits for 11 |
| 140–180 | 40 min | Write and run original tests, then assemble one submission | Predictions, output, explanation of one result |

### 0–45 minutes · What can one comparison eliminate?

- **0–10.** Mark `front = 0` and `rear = 5`. Ask students to point to each card visited by `linear_search(7)` and `linear_search(8)`. Count four visits for the hit and six for the miss. Ask why an unused slot containing 0 cannot satisfy a search.
- **10–28.** Use the binary-search code slide. Before each reveal, have students name the inclusive bounds and the lower midpoint. Searching for 7 reads 5, 9, 7 and returns array index 3. At each unequal comparison, ask which candidate indices remain.
- **28–40.** Have pairs trace 8. At bounds `[3, 3]` they must still inspect one value. Reading 7 moves `low` to 4 with `high` at 3, ending the search. Ask students to identify the statement that makes each interval shorter.
- **40–45.** Give students a five-minute individual pause before group discussion. Ask them to write which range remains after probing 9 for target 8, which comparison empties it, and why no padding zero can be returned. Keep the initial answers for their final reflection.

### 45–105 minutes · Where do the children go?

- **45–65.** Ask the class to choose the root key from each range before assigning any node indices. Start with `nodes_size == 0`. Give one pair the left subtree and another pair the right. Have the left pair fill the pool first, then the right pair. Each pair allocates children before their parent. The node keys in slot order are 3, 1, 7, 11, 9, 5. Ask why the caller must keep the returned root index 5. Check the distinct-key and free-space requirements for conversion.
- **65–82.** Read the six keys in inorder. Keep a drawing of this tree for the shape comparison. On the lab slide for `bst_search`, start the marker at `&root`. Both searches visit 5, 9, 7. For target 7 the marker stops at `&nodes[4].left`, which holds node index 2. Ask students to locate the same key at array index 3. For target 8 the marker takes one more link and stops at `&nodes[2].right`, which holds `-1`. Ask what `link` and `*link` mean at each endpoint.
- **82–105.** Save `int *link = bst_search(&root, 8);` and have students predict `*link` and `nodes_size` before and after `bst_add(&root, 8)`. Insertion calls the same search, then writes slot 6 into the empty link. The call returns no value. Read the index through the saved address and search again in both structures. Repeat the insertion. Why does the link still hold 6 with seven slots allocated? If the pool were full, what would `new_node` return and what would `bst_add` store in the empty link?

### 105–140 minutes · Which link changes, and how long is the search path?

- **105–125.** On the deletion slide, ask what goes into the incoming link for a leaf or a node with one child. Keep 8 in the tree and trace `bst_delete(&root)` on the board. Move a second marker, `next`, from `&nodes[5].right` to `&nodes[4].left`. Copy successor key 7 from slot 2 to root slot 5. Before revealing `bst_delete(next)`, ask which link must now lead to 8. The call changes `nodes[4].left` from 2 to 6. Check the demo and count six reachable nodes and seven allocated slots. Ask students to predict `binary_search(5)` and `*bst_search(&root, 5)`, then explain why another deletion through that search link does nothing.
- **125–140.** Start an independent tree in a fresh pool with `int chain_root = -1;`. Insert the six original keys in ascending order using `bst_add(&chain_root, key)` each time. Compare its drawing with the original six-node conversion. Searching for 11 visits 5, 9, 11 in the converted tree and all six keys in the chain. The edge heights are 2 and 5. Ask why the two inorder lists agree and how a path of `h` edges can visit `h + 1` nodes.

### 140–180 minutes · What evidence checks each prediction?

- **140–150.** Students draft one new case for an active array range, one for a tree search path or insertion link, and one for a boundary such as a singleton or full pool. Ask each student to write an expected index, link, or count before opening the [student test file](../code/tests/test_lab_student.c).
- **150–170.** Students add their three checks and run `make -C code core student-tests demo` from the module directory. When a case depends on an earlier case, ask which globals it inherits. Set both active bounds for a new array fixture. Before resetting `nodes_size` for an independent tree, discard previous root indices and saved link addresses. Keep the test output and investigate any mismatch against the recorded prediction.
- **170–180.** Use the [evidence record](../student/evidence_template.md) to collect one submission. Students include the workbook traces, labeled trees or equivalent descriptions, the links changed by insertion and deletion, three original checks with test output, and one prediction confirmed or revised using a specific observation. Use the [rubric](../student/rubric.md) and [answer key](answer_key.md) to assess it. Close by asking why an array midpoint shortens the remaining interval while a child link can lead into a chain.
