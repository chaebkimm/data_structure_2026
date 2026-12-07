# Module 12 — Binary Search and Binary Search Trees

Where does a search for 8 stop in a tree holding 1, 3, 5, 7, 9, and 11? Use the [English textbook](student/textbook.md) or [Korean textbook](student/textbook_korean.md) alongside the [concept slides](student/ppt_material.md) and [lab slides](student/ppt_lab_material.md).

1. Record your predictions in the [workbook](student/class_material.md). Trace the array indices examined when looking for 7 and 8.
2. Follow the [lab handout](student/lab.md) to build the tree from the same array. Label each node with its key and pool index. Save the link returned by `bst_search(&root, 8)` and record the index it holds before and after each of two calls to `bst_add(&root, 8)`.
3. Delete the root with `bst_delete(&root)`. Trace which key is copied into the root and which link now leads to 8. Check your drawing against the [BST diagrams](diagrams/bst_models.md) and the [C source](student/lab.c).
4. Compare the path to 11 in the original tree and in a fresh tree built by ascending insertions. Extend the [student tests](code/tests/test_lab_student.c) with an active-range case, a tree path or insertion-link case, and a boundary case. Use the [evidence record](student/evidence_template.md) and [rubric](student/rubric.md) to assemble one submission.

From the extracted directory, run both test programs and the [worked demo](student/lab_driver.c).

```sh
make -C code core student-tests demo
```

In PowerShell, run `./code/build.ps1 -Target all`. The [code guide](code/README.md) lists the individual build targets.
