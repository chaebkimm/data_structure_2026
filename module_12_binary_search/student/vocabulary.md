# Module 12 Vocabulary — Array Search and BSTs

Use these terms when labeling the traces and trees in the [class workbook](class_material.md). The examples use the six keys in the [lab](lab.md).

| Term | Meaning in this lab |
| --- | --- |
| Search key | The value to find. In `bst_search(&root, 7)`, the search key is 7. |
| Active range | The occupied part of the array, from `front` through `rear`. Both endpoints are included. |
| Linear search | Visit each active position in order until the key matches or the range ends. |
| Binary search | In an ascending array, compare the key with `arr[mid]`. On a miss at the midpoint, continue on the side that could still contain the key. |
| Midpoint | `(low + high) / 2` in this lab. For indices 0 through 5 the lower midpoint is index 2, which holds 5. |
| Empty range | A range with `low > high`. Binary search returns `-1` once its remaining range is empty. |
| BST ordering | At each node, every key in its left subtree is smaller and every key in its right subtree is larger. The tree stores each key once. |
| Node pool | The fixed array `nodes[CAP]`. The allocation count `nodes_size` gives the next free index while space remains. A removed node’s slot stays allocated. |
| Node index | A position in `nodes`. After building the sample tree, key 7 is at node index 2 and array index 3. |
| Root | The first node visited in a tree search. The variable `root` holds its index, or `-1` for an empty tree. `&root` is the address of that variable. |
| Child link | A node's `left` or `right` field stores a child index. The value `-1` marks an empty child position. |
| Link address | The address of the root variable or a child field. In the original tree, `int *link = bst_search(&root, 8);` gives `link == &nodes[2].right`. Inserting 8 changes `*link` from `-1` to 6. |
| Leaf | A node whose two child links are empty. Each newly inserted key starts as a leaf. |
| Search path | The sequence of nodes visited for one key. Count one visit each time the search inspects a node. |
| Inorder traversal | Visit the left subtree, the node, then the right subtree. This visits the BST's keys in ascending order. |
| Inorder successor | The node with the next key in ascending order. For a node with two children, its successor is the leftmost node in its right subtree. Deleting root key 5 copies its successor’s key, 7, into the root. |
| Reachable node | A node you can visit by starting at the root and following child links. After inserting 8 and deleting 5, six nodes are reachable and seven slots are allocated. |
| Tree height | The length of the longest path from the root to a leaf. Counting edges, a chain of six nodes has height five. Searching for its deepest key visits six nodes. |
