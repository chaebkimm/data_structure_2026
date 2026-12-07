# Module 12 — Binary Search and Binary Search Trees

Where does a search for 8 stop, and what happens when we insert it there? The [lab](student/lab.md) follows the same six keys through a linear scan, a binary search, and a binary search tree (BST). Start with `arr[0..5] = {1, 3, 5, 7, 9, 11}` in the [C source](student/lab.c). The array and the tree's node pool each have 12 slots.

## Follow a key through both structures

| Experiment | What to trace |
| --- | --- |
| Search the array for 7 and 8 | Record each inclusive binary-search range and its midpoint. A successful search returns an index into `arr`. |
| Build the tree with `convert_bst(front, rear)` | Use strictly increasing keys and one free node slot per key. Children are allocated before their parent. Save the returned root index. |
| Search the tree for 7 and 8 | `bst_search(&root, 7)` returns `&nodes[4].left`. That link holds node index 2, where 7 is stored. Searching for 8 returns `&nodes[2].right`, which holds `-1`. |
| Insert 8 twice | Save the link returned by the search for 8. The first `bst_add(&root, 8)` writes 6 to that link. After the second call the link still holds 6 and `nodes_size` is still 7. |
| Delete root key 5 | Call `bst_delete(&root)` after inserting 8. Root slot 5 takes the successor key 7, and 9’s left link now leads to 8. Count six reachable nodes and seven allocated slots. |
| Compare two trees holding the six original keys | In a fresh pool, set `int chain_root = -1;` and pass `&chain_root` for each insertion in ascending order. Compare the route to 11 with the route in the original midpoint-built tree. |

In [Module 13](../module_13_llrb/README.md), you'll insert increasing keys into a left-leaning red–black tree and see how it restores balance.

## Worksheets and submission

Read the [English chapter](student/textbook.md) or [Korean chapter](student/textbook_korean.md). Record predictions in the [class workbook](student/class_material.md), then compare the interval traces and labeled trees with the [worked diagrams](diagrams/bst_models.md). The [concept slides](student/ppt_material.md), [code slides](student/ppt_lab_material.md), and [vocabulary sheet](student/vocabulary.md) explain the ordering and index conventions.

Extend the [student tests](code/tests/test_lab_student.c) with the three cases in the lab. Assemble one submission using the [evidence record](student/evidence_template.md) and [rubric](student/rubric.md).

## Run the tests and demo

From this module directory, run the two test programs and the [worked demo](student/lab_driver.c). Each includes the supplied C source.

```sh
make -C code core student-tests demo
```

In PowerShell, run the same three programs with one command.

```powershell
./code/build.ps1 -Target all
```

The [core tests](code/tests/test_lab_core.c) check array ranges, tree construction, the links returned by search, insertion, deletion, and pool capacity. The demo shows how those links change in the six-key example.

## Package the student edition

For teaching, use the [lesson plan](instructor/lesson_plan.md) and [answer key](instructor/answer_key.md). From this directory, run `python3 release/prepare_student_release.py` to create `dist/module_12_binary_search.zip`. The [release manifest](release/release_manifest.md) lists the student materials and the checks to run after extracting them.
