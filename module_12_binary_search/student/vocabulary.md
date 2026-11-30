# Module 12 Vocabulary — Array Search and BSTs

Use these terms when labeling the traces and trees in the [class workbook](class_material.md). The examples use the six keys in the [lab](lab.md).

| Term | Meaning in this lab |
| --- | --- |
| Search key | The value to find. In `bst_search(root, 7)`, the search key is 7. |
| Active range | The occupied part of the array, from `front` through `rear`. Both endpoints are included. |
| Linear search | Visit each active position in order until the key matches or the range ends. |
| Binary search | In an ascending array, compare the key with `arr[mid]`. On a miss at the midpoint, continue on the side that could still contain the key. |
| Midpoint | `(low + high) / 2` in this lab. For indices 0 through 5 the lower midpoint is index 2, which holds 5. |
| Empty range | A range with `low > high`. Binary search returns `-1` once its remaining range is empty. |
| BST ordering | At each node, every key in its left subtree is smaller and every key in its right subtree is larger. The tree stores each key once. |
| Node pool | The fixed array `nodes[CAP]`. When a slot is available, `nodes_size` is the index where the next node will be stored. |
| Node index | A position in `nodes`. After building the sample tree, key 7 is at node index 2 and array index 3. |
| Root | The first node visited in a tree search. `convert_bst` returns its index after building the two subtrees. |
| Child link | A node's `left` or `right` field stores a child index. The value `-1` marks an empty child position. |
| Leaf | A node whose two child links are empty. Each newly inserted key starts as a leaf. |
| Search path | The sequence of nodes visited for one key. Count one visit each time the search inspects a node. |
| Inorder traversal | Visit the left subtree, the node, then the right subtree. This visits the BST's keys in ascending order. |
| Tree height | The length of the longest path from the root to a leaf. Counting edges, a chain of six nodes has height five. Searching for its deepest key visits six nodes. |
