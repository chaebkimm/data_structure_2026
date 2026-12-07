# Module 12 Rubric — Binary Search and BSTs

Assess the [lab](lab.md), [workbook](class_material.md), and [evidence record](evidence_template.md) together as one submission worth 100 points.

| Criterion | Points | Full-credit evidence |
| --- | ---: | --- |
| Array searches | 20 | Traces linear and binary search for 7 and 8 using the inclusive active range. Records the linear visits and binary midpoints and bounds, explains why the interval becomes empty for 8, and accounts for the unused zeros. |
| Tree construction and search | 25 | Builds the six-node tree from strictly increasing keys with enough free slots. Labels keys, slot indices, and child links and explains why the root is allocated last. Traces both searches. Key 7 is at array index 3. Its tree search returns `&nodes[4].left`, which holds 2. Searching for 8 returns `&nodes[2].right`, which holds `-1`. |
| Original tests and reproducible results | 20 | Runs one original case each for the active array range, a tree path or insertion link, and a boundary condition. Gives starting inputs, predicts and checks a result for each, and supplies the commands and output for `core` and `student-tests`. |
| Insertion and deletion | 25 | Shows `nodes[2].right` changing from `-1` to 6 on the first insertion of 8. The second leaves that link at 6 and the pool at seven allocated slots. Shows how `bst_delete(&root)` copies 7 into slot 5 and changes `nodes[4].left` from 2 to 6 to keep 8 reachable. Counts six reachable nodes and seven allocated slots and checks both edits against the original array. |
| Tree shape, cost, and reflection | 10 | Compares the converted tree with a fresh tree built by successive insertions. Both give the same inorder keys. Explains why searching for 11 visits three nodes in the converted tree and six in the insertion-built tree. Uses a trace or test to confirm or revise one prediction. |
| **Total** | **100** | |

A drawing, node table, labeled text description, or oral explanation can show the same tree relationships. Award reasoning credit from the submitted traces and explanations even if a test fails. Grade the recorded operations and results independently of drawing quality or completion speed.
