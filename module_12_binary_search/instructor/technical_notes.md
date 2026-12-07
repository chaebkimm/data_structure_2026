# Module 12 Technical Notes — Binary Search and BSTs

The input array and node pool each have 12 slots. The active array spans indices 0 through 5 and holds `{1, 3, 5, 7, 9, 11}`. A tree link is an integer stored in the root variable or in a node’s `left` or `right` field. It holds a node-pool index or `-1` for an empty subtree. A node can store `-1` as data because keys and links occupy separate fields. [C source](../student/lab.c) · [Lab handout](../student/lab.md)

## Function contracts

| Operation | Caller conditions | Result and state |
| --- | --- | --- |
| `linear_search(target)` | For a nonempty range, `0 <= front <= rear < CAP`. Any key order is valid. | Scans left to right. Returns the first matching array index or `-1` on a miss. |
| `binary_search(target)` | Same bounds, with active keys in ascending order. | Uses the lower midpoint `(low + high) / 2` of the inclusive interval. Equality returns the matching midpoint, including when the range contains duplicates. An empty interval returns `-1`. |
| `new_node(val, l, r)` | Maintain `0 <= nodes_size <= CAP`. For a valid tree, each child is `-1` or a valid node index. | Copies all three fields into the next slot and returns its index. A full pool returns `-1` and preserves the pool. |
| `convert_bst(low, high)` | A nonempty range lies inside the array, its keys are strictly increasing, and at least `high - low + 1` pool slots are free. | Builds left subtree, right subtree, then parent. Returns the subtree's root index. An empty range returns `-1` and consumes zero slots. |
| `bst_search(&root, val)` | Pass the address of a root index for a valid strict BST. An empty tree has `root == -1`. The search may also start at a child field. | Returns the address of the link where the search ends. Dereferencing it gives the matching node index on a hit or `-1` on a miss. On an empty tree or a root match, the returned address is `&root`. |
| `bst_add(&root, val)` | Pass a writable root variable for a valid strict BST. | Returns `void`. It searches once. An existing key uses no slot. At an empty link it writes the index of a new leaf. If the pool is full, `new_node` returns `-1` and the link stays empty. |
| `inorder_traversal(i)` | Pass a subtree’s root **index**, or `-1` for an empty subtree. | Visits the left subtree, reads the node’s key, then visits the right subtree. The keys are read in ascending order. The supplied function produces no output. |
| `bst_delete(ptr)` | Pass the address of the incoming link, such as `&root` or the result of `bst_search(&root, val)`. | Returns `void`. An empty link ends the call. For a leaf or a node with one child, it writes `-1` or the surviving child’s index into the link. With two children, it copies the inorder successor’s key into the node and removes the successor through its incoming link. The removed slot stays allocated. |

Both array searches read only active slots. For an empty fixture such as `front = 0, rear = -1`, both return `-1` before any array read. On a binary-search miss, the bounds cross after `high = mid - 1` or `low = mid + 1`. For any nonempty valid range the midpoint sum is at most 22.

Conversion copies keys into separate node records. On a valid build of `n > 0` keys starting at `nodes_size == s`, it uses slots `s` through `s + n - 1`, with the root in the last slot. Insufficient space violates the conversion precondition. In this implementation the remaining slots can all be consumed by recursive allocations before the root allocation returns `-1`.

## Sample and fixture setup

Converting the initial array puts root key 5 in slot 5. Searching for 7 visits 5 → 9 → 7 and returns `&nodes[4].left`. That link holds 2, while both array searches return 3. Searching for 8 returns `&nodes[2].right`, which holds `-1`. The first `bst_add(&root, 8)` writes 6 into this field. The second finds 8 there, so `nodes_size` stays at 7. Both array searches still miss 8.

Deleting the root with `bst_delete(&root)` copies successor key 7 from slot 2 into root slot 5. The call `bst_delete(next)` changes `nodes[4].left` from 2 to 6, so key 8 is now the left child of 9. Six nodes remain reachable, although seven slots are allocated. A fresh search for 8 now returns `&nodes[4].left`. The earlier address `&nodes[2].right` belongs to the detached node. [Worked traces](answer_key.md)

To reuse the pool for an independent fixture, discard the old roots, node indices, and saved link addresses before resetting `nodes_size = 0`. Start an insertion-built tree with `int root = -1;` and pass `&root` to every call to `bst_add`. The first successful insertion writes the new index into `root`. Each array fixture sets its active values, `front`, and `rear` separately.

## Work and storage

Count one visit per inspected key. On `n > 0` keys, a scan visits at most `n`, and binary search at most `floor(log2(n)) + 1`. Both use constant working space. Midpoint conversion allocates `n` nodes in linear time and uses logarithmic call-stack space. The fixed input array and node pool reserve all 12 slots each from the start.

In a nonempty tree of edge height `h`, lookup and insertion visit at most `h + 1` existing nodes and use constant working space. The converted sample has height 2. Searching for 11 visits three nodes. Inserting the six keys into an empty tree in increasing order yields height 5 and six visits for 11.

Given the incoming link, deleting a node with at most one child takes constant time. For a node with two children, the successor search descends along the right subtree’s left edge. The recursive removal of the successor finishes in one call because the successor has no left child. Deletion by key, including the initial lookup, takes `O(h + 1)` time and constant working space. Inorder traversal takes linear time in the number of reachable nodes and `O(h + 1)` call-stack space.

## Verification

From the Module 12 directory, run `make -C code core student-tests demo`. Each target compiles a separate program that includes the lab source once and starts with fresh globals.

- The core suite checks array ranges, postorder allocation, two trees sharing a pool, and the addresses returned by lookup. It exercises empty-tree insertion, signed extremes, duplicates, each deletion case, and a full pool that stays full after deletion. [Core tests](../code/tests/test_lab_core.c)
- The student suite checks the links for 7 and 8, duplicate insertion, and deletion of root key 5 with 8 still reachable. Students extend it with an active-range case, a tree path or insertion-link case, and a boundary case. [Student tests](../code/tests/test_lab_student.c) · [Handout](../student/lab.md)
- The demo prints array indices and dereferenced BST search results. It traces the field written when 8 is inserted, repeats the insertion, then deletes root key 5 and shows the new link to 8. [Driver](../student/lab_driver.c) · [Expected output](../code/README.md)
