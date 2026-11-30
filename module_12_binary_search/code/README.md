# Module 12 Code — Binary Search and Binary Search Trees

The [lab source](../student/lab.c) searches the six keys `1, 3, 5, 7, 9, 11` in an array and builds a BST from the same keys. Each driver or test includes `lab.c` and compiles as a separate executable.

## Build and run

From the **Module 12 directory**, run all three targets with a C11 compiler and Make.

```sh
make -C code core student-tests demo
```

The default command `make -C code` runs the same three targets. In PowerShell, run `./code/build.ps1 -Target all`. The individual PowerShell targets are `core`, `student`, and `demo`. Add `-Sanitize` for a sanitizer build where supported. With Make, use `CC` and `CFLAGS` to select the compiler and flags, and `-B` to force a rebuild when changing flags.

| Make target | What it runs |
| --- | --- |
| `core` | [Core tests](tests/test_lab_core.c) for inclusive array ranges, postorder node allocation, BST search and insertion, duplicates, and pool capacity. |
| `student-tests` | [Student checks](tests/test_lab_student.c) for the six-key example. Extend these with the three cases in the [lab handout](../student/lab.md). |
| `demo` | [Worked example](../student/lab_driver.c) showing the indices returned for 7 and 8 before insertion, then the effects of inserting 8 twice. |

## Read the demo output

```text
Active array: 1 3 5 7 9 11
Root: key 5 at node 5
Key 7: linear array index 3, binary array index 3, BST node index 2
Key 8: linear array index -1, binary array index -1, BST node index -1
Insert 8: right child of 7 is node 6 (7 nodes used)
Key 8: linear array index -1, binary array index -1, BST node index 6
Insert 8 again: node 6 (7 nodes used)
```

Read a successful array search result as an index into `arr`. Read a successful BST result as an index into `nodes`. The first insertion stores 8 in the tree. The second finds that same node, so the pool count stays at seven.
