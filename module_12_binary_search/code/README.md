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
| `core` | Checks inclusive array ranges, postorder node allocation, the links returned by tree search, empty-tree insertion, duplicate keys, full pools, and deletion of nodes with zero, one, or two children. [Core tests](tests/test_lab_core.c) |
| `student-tests` | Checks the links found for 7 and 8, both insertions of 8, and deletion of root key 5. Add the three cases from the lab to this test suite. [Student checks](tests/test_lab_student.c) · [Lab handout](../student/lab.md) |
| `demo` | Prints the array and node indices, the child link that receives 8, and the link that keeps 8 reachable after deleting the root. [Worked example](../student/lab_driver.c) |

## Read the demo output

```text
Active array: 1 3 5 7 9 11
Root: key 5 at node 5
Key 7: linear array index 3, binary array index 3, BST node index 2
Key 8: linear array index -1, binary array index -1, BST node index -1
Find 8: nodes[2].right holds -1
Insert 8: nodes[2].right now holds 6 (7 slots allocated)
Key 8: linear array index -1, binary array index -1, BST node index 6
Insert 8 again: node 6 (7 slots allocated)
Delete root key 5: node 5 now holds 7 (7 slots allocated)
nodes[4].left now leads to key 8 at node 6
Key 5: linear array index 2, binary array index 2, BST node index -1
```

The two array searches return indices into `arr`, or `-1` on a miss. Tree search returns the address of the link where it stops. The demo prints `*bst_search(&root, key)`, the node index stored in that link. Before insertion, searching for 8 returns `&nodes[2].right`, which holds `-1`. The first `bst_add(&root, 8)` writes 6 there. The second finds 8 already present and uses no additional slot.

Deleting root key 5 copies its successor key 7 into root slot 5 and changes `nodes[4].left` from 2 to 6. The old successor slot stays allocated. Six nodes are reachable from the root, while `nodes_size` is still seven.
