# Module 12 Technical Notes — Binary Search and BSTs

The [C source](../student/lab.c) keeps the input array and the tree in separate fixed arrays of 12 slots each. In the [lab](../student/lab.md), `arr[front..rear]` initially contains `{1, 3, 5, 7, 9, 11}` at indices 0 through 5. Each child link is a node-pool index. The value `-1` in a link or root index denotes an empty subtree. A key of `-1` is valid because the searches return indices.

## Array and node contracts

| Operation | Caller conditions | Result and state |
| --- | --- | --- |
| `linear_search(target)` | For a nonempty range, `0 <= front <= rear < CAP`. Any key order is valid. | Scans left to right. Returns the first matching array index or `-1` on a miss. |
| `binary_search(target)` | Same bounds, with active keys in ascending order. | Uses the lower midpoint `(low + high) / 2` of the inclusive interval. Equality returns the matching midpoint, including when the range contains duplicates. An empty interval returns `-1`. |
| `new_node(val, l, r)` | Maintain `0 <= nodes_size <= CAP`. For a valid tree, each child is `-1` or a valid node index. | Copies all three fields into the next slot and returns its index. A full pool returns `-1` and preserves the pool. |
| `convert_bst(low, high)` | A nonempty range lies inside the array, its keys are strictly increasing, and at least `high - low + 1` pool slots are free. | Builds left subtree, right subtree, then parent. Returns the subtree's root index. An empty range returns `-1` and consumes zero slots. |
| `bst_search(i, val)` | Start at `-1` or the root of a valid strict BST. Live links lead to allocated nodes and form an acyclic tree. | Returns the matching node index, or `-1` when the next subtree is empty. |
| `bst_add(i, val)` | Same tree contract as lookup. | An existing key returns its slot even in a full pool. A new key takes one free slot and becomes a leaf. If full, the missing key returns `-1` and the count and links retain their values. |

Both array searches read only active slots. For an empty fixture such as `front = 0, rear = -1`, both return `-1` before any array read. On a binary-search miss, the bounds cross after `high = mid - 1` or `low = mid + 1`. For any nonempty valid range the midpoint sum is at most 22.

Conversion copies keys into separate node records. On a valid build of `n > 0` keys starting at `nodes_size == s`, it uses slots `s` through `s + n - 1`, with the root in the last slot. Insufficient space violates the conversion precondition. In this implementation the remaining slots can all be consumed by recursive allocations before the root allocation returns `-1`.

## Sample and fixture setup

Converting the initial array builds key 5 at node slot 5. Searching for 7 visits keys 5 → 9 → 7 and returns node index 2. Both array searches return array index 3 for that key. Searching for 8 reaches the empty right link of key 7. The first insertion attaches slot 6 at `nodes[2].right`. The duplicate returns 6 with seven slots in use. Array search still misses 8. The [answer key](answer_key.md) gives the full table and traces.

For an independent tree fixture, reset `nodes_size = 0` and discard all saved roots and node indices first. The next allocation overwrites its slot's three fields. For manual insertion into an empty tree, save the first successful `bst_add(-1, val)` result as the root. On subsequent insertions through that root the return identifies the inserted or existing key. Array fixtures set their own active values, `front`, and `rear`.

## Work and storage

Count one visit per inspected key. On `n > 0` keys, a scan visits at most `n`, and binary search at most `floor(log2(n)) + 1`. Both use constant working space. Midpoint conversion allocates `n` nodes in linear time and uses logarithmic call-stack space. The fixed input array and node pool reserve all 12 slots each from the start.

In a nonempty tree of edge height `h`, lookup and insertion visit at most `h + 1` existing nodes and use constant working space. The converted sample has height 2. Searching for 11 visits three nodes. Inserting the six keys into an empty tree in increasing order yields height 5 and six visits for 11.

## Verification

From the Module 12 directory, run `make -C code core student-tests demo`. Each target compiles a separate program that includes the lab source once and starts with fresh globals.

- The [core suite](../code/tests/test_lab_core.c) checks the exact six-node layout, all nonempty contiguous subranges of a 12-key fixture, empty ranges, unsorted linear search, and two trees sharing the pool. It exercises empty-tree insertion, signed extremes, duplicates and full-pool rejection.
- The [student suite](../code/tests/test_lab_student.c) checks the supplied fixture, the link written for 8, subsequent lookup, the array miss and duplicate handling. The [handout](../student/lab.md) asks students to add an active-range case, a tree path or insertion-link case, and a boundary case.
- The [demo](../student/lab_driver.c) prints both index types for 7 and 8, then shows what changes after inserting 8 twice. The [code README](../code/README.md) includes its expected output.
