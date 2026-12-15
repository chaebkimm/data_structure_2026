# Chapter 13. Left-leaning red–black trees

Insert keys from largest to smallest into an empty binary search tree. Every comparison sends the new key left, so each key after the first becomes the left child of the previous minimum. The tree is now a line. Finding the minimum means visiting every node. We will let a node hold keys side by side, then see how a binary tree can keep those keys together as we insert keys and remove the minimum.

## Thinking logically

### Where can we put the next smallest key?

A node in a 2–3 tree can hold two data keys side by side in sorted order. A new smallest key still belongs in the leftmost leaf. If that leaf holds one key, put the new key beside it on the left. The leaf is now full, and the path to the minimum stays the same length.

### How do we choose a child when a node holds more than one key?

Check for a match among the keys in the current node. A target smaller than the first key goes to the leftmost child. A target larger than the last goes to the rightmost child. If it lies between two keys, take the child between them. Only that child covers the target’s range. At a leaf we can finish the search there, whether we find a match or a place for a new key.

### Where does the middle key go when a leaf fills up?

When the leaf already holds a pair of keys, put the incoming key in order with the pair. The middle key rises to the parent, and the smaller and larger keys stay behind in neighboring leaves. The parent used to have one link to the whole range. It now has a link to each leaf, one on either side of the promoted key. A search for that key ends in the parent.

### When does a split make the tree taller?

A parent with room takes the promoted key. If the parent is full, split it too. Its children already cover consecutive ranges, so keep the children below the promoted key together on the left and those above it together on the right. Each subtree keeps its depth. If the root splits, the middle key needs a new root above both pieces. Only then does every leaf move down a level together.

### If new keys keep arriving on the left, what changes on the right?

A split below the root gives the parent another child in a range it already covered. A search on the far right can follow exactly the path it took before. A root split gives that search a new first step, just as it does on the left. The tree can have more keys in one branch than another while every leaf is still equally far from the root.

### How can binary links keep the keys of a 2–3 node together?

A key that sits alone can occupy one binary node. For keys that sit side by side, put the larger one above the smaller one and color the link to its left child red. A search for a key between them goes left from the larger key, then right from the smaller one. That path reaches the child whose range lies between the two keys.

After an update, check the drawing. Smaller keys must still be on the left and larger keys on the right. The root of a nonempty tree is black. Red links lean left and never follow one another. Count the black nodes on any path that ends at a missing child. Every path must give the same count.

### What happens if a new key makes a red link lean right?

Attach the new key on a red link so it joins the leaf group. If only the right link is red, rotate left to bring the larger key up. The old root becomes its red left child. Both keys still belong to the same group, and the promoted child takes the old root’s incoming color.

### How does a full leaf split in the binary drawing?

When keys arrive in descending order, a new minimum can extend a red left link with another red left link. Rotate right to put the key between those links above the other two. Both child links are now red. Flip the colors so the outer keys head separate groups and the middle key can join the group above. If the split reaches the root, color the root black.

### What should we record in an insertion trace?

Insert keys from largest to smallest and pause just before a full leaf splits. Mark the key that should rise in the 2–3 tree. On the binary drawing, record who becomes whose child after the rotation. Then leave the links in place and record only the colors changed by the flip. After the root is settled, group the keys again and check the black count on paths through each side.

### Optional deletion — why prepare the leftmost child?

To find the smallest key in a 2–3 tree, follow the leftmost child at every branch. The minimum is in the leaf at the end of that path. Taking the only key from a nonroot leaf would leave its parent pointing to an empty child. We can prevent that before going down. If the child has a spare key, enter it. Otherwise, look at the sibling immediately to its right and the parent key between them.

### Which key can the right sibling lend?

Bring the parent’s separator down into the child and move the sibling’s smallest key up into the parent. If the sibling has children, its leftmost subtree must come across too. Its keys fall between the old separator and the new one, so it now belongs on the receiving child’s far right. A search for any of those keys still lands in the correct range. The left group can now give up a key while the right group still has one of its own.

### What if neither child has a key to spare?

Bring the separator down from the parent and join the children around it. The keys and child ranges from the left still come before those from the right. The parent replaces its old links with a link to the joined node. Continue left inside it. When the call returns, split any group that still holds too many keys. A parent below the root can afford to give up a separator because it was prepared on the way down.

### When does removing the minimum make the tree shorter?

Watch the root when it gives up its last separator. Its children have come together and the search continues inside the joined group. If that group fits in an ordinary node after deletion, it can serve as the new root. Every leaf moves up one level. If that group splits again, its promoted key occupies the root and the tree keeps its height. Removing the last key leaves an empty tree.

### What changes if the key to remove is in a parent?

For a chosen key, go to the child immediately to its right and find the least key there. This successor can take the original key’s place while keeping both neighboring ranges in order. Then remove the successor from its original leaf. A descent elsewhere in the tree may borrow from the left sibling, in which case its largest key rises and its rightmost subtree comes across. The C routine follows only the minimum, so we can keep our attention on the right sibling for its borrow.

### Why join the children before deciding whether to borrow?

If the left child exists, look for a red link into it or a red link to its own left child. Either means we can descend. Otherwise the left group needs a spare key. Color the current node black and both children red. The old separator now belongs to the left child’s group. Joining the left key, the separator, and a single right key makes a temporary 4-node. We can continue left. If the right sibling brought a pair of keys, we have a temporary 5-node. The old separator has come down, and we still need to send the sibling’s smaller key up in its place.

### How do the rotations bring the sibling’s smaller key to the top?

Follow just that key. It starts to the right of the old separator and then to the left, underneath the sibling’s larger key.

- Rotate right at the sibling. Its smaller key is now the old separator’s immediate right child. The subtree between the sibling’s keys becomes the larger key’s left subtree.
- Rotate left at the old separator. The same smaller key is now on top. The subtree between it and the old separator becomes the old separator’s right subtree.
- Flip the colors at the top. The smaller sibling key can now serve as the separator. The old separator stays paired with the original left child, and the larger sibling key heads the group on the right.

### When can we clear the link to the minimum?

At the end of the prepared path, the current node has no left child. A red right child would lean the wrong way, and a black right child would put an extra black node on that path. Clear the link to this leaf, apply the insertion repairs on the way back up, and color the surviving root black.

## Calculating efficiency

### How many levels can a search visit?

Each internal node of the 2–3 tree has at least two children. Because all leaves have the same depth, each additional level at least doubles the minimum number of leaves. A tree with n keys can therefore have only O(log n) levels.

Now count the binary nodes along a search path. Enter a group at its black node. Following a red link costs one extra step inside the group. A red node cannot have a red child, so the next step must enter a new group or end at a missing link. Even a path that takes every available red link visits at most twice as many keyed nodes as there are groups on the path. Its worst-case search time is still O(log n).

### How much work does an update add along that path?

Insertion compares keys on the way down and checks the links on the way back up. Removing the minimum also prepares the left child before descending. At each level, only a bounded number of links and colors can change. Both updates therefore take O(log n) time in the worst case.

### What do we gain by keeping the keys in order?

To read the keys in increasing order, visit the left subtree, then the current key, then the right subtree. This inorder traversal visits each stored key once and takes O(n) time. For membership queries alone, a hash table can find a key in constant expected time when the keys spread evenly and the load factor stays bounded.

### How much storage do the updates use?

The global array holds the node records for the lifetime of the program. Removing a key unlinks its node and leaves its array position occupied. An active insertion call needs the incoming link’s address, the key being inserted, a local node index, and a place to resume after its child returns. The child call uses its own frame but reads the same array. There are at most O(log n) active frames, each with a bounded amount of local storage, so the extra stack space is O(log n).

## Glossary

### 2–3 tree

A balanced search tree whose nodes are 2-nodes or 3-nodes and whose leaves all have the same depth.

### 2-node

A node that holds one key and, when internal, has a child on either side of that key.

### 3-node

A node that holds two ordered keys and, when internal, has three children. The middle child holds the keys between the two.

### 4-node

A temporary group of three ordered keys. It can form when a full node accepts another key or when two 2-nodes merge around a separator.

### 5-node

A temporary group of four ordered keys. It can form during minimum deletion when a 2-node joins with its separator and a sibling that has a spare key.

### Separator

A key in an internal node that divides the key ranges of adjacent children.

### Successor

The least stored key greater than a given key.

### Split

To send a middle key up and separate the keys and children on either side into groups of their own.

### Borrow

To move a spare key from an adjacent sibling through the parent. The child receives the old separator, and the sibling supplies the new one.

### Merge

To combine adjacent children and the separator between them into a single group.

### Left-leaning red–black tree (LLRB)

A binary search tree that represents a 2–3 tree using one binary node per key and a red left link between the keys of a 3-node.

### Red link

A link joining two keys in the same 2–3 node. The child stores the color of its incoming link.

### Black link

A link from a key in one 2–3 node to a child in a different 2–3 node.

### Black height

In this chapter, the number of black keyed nodes on a path from the root to a missing child. The count includes the black root and excludes the missing child.

### Rotation

A change of subtree root that raises a child and reconnects the subtree between the two keys to preserve their order.

### Color flip

A change to the colors of a node and its children that splits or joins groups while keeping the binary links in place.

## Invariant

An empty tree has no root. In either representation, every node in a nonempty tree is reachable by exactly one path from the root. Check the trees after an insertion or deletion has finished.

### What must hold in a 2–3 tree?

- **Keys.** Every node, including the root, holds one or two keys in increasing order. Each stored key occurs once in the tree.
- **Children.** A leaf has no children. An internal node with one key has exactly two children. An internal node with two keys has exactly three.
- **Search ranges.** Every key in the leftmost child’s subtree is smaller than the first key in the parent. Every key in the rightmost child’s subtree is larger than the last. When there is a middle child, every key in its subtree lies strictly between the parent’s keys. These bounds apply all the way down each subtree.
- **Depth.** All leaves are the same distance from the root. The root itself may be the only leaf.

### How can a 2–3 tree change height and still satisfy those rules?

A split below the root leaves the two pieces at the original depth. A split at the root adds a new root above both pieces, so every leaf gains a level together. During deletion, if the root gives up its last separator and its merged child fits in a single node after repair, that child becomes the root. Every leaf then loses a level together. A 4-node or 5-node may form while keys move, but each group must fit in an ordinary 2-node or 3-node when the update returns.

### What must hold in a left-leaning red–black tree?

- **Binary search order.** Each binary node stores one key. Every key in its left subtree is strictly smaller and every key in its right subtree is strictly larger.
- **Root color.** A nonempty tree has a black root.
- **Link direction.** Every red link goes to a left child.
- **Adjacent colors.** A red node has no red child. A path can never take two red links in succession.
- **Black height.** Every path from the root to a missing child contains the same number of black nodes. Include the black root and stop before the missing child. For an empty tree the count is zero.

### How do the binary rules recover the 2–3 tree?

Read a black node and its red left child as a single group. The keys appear in order, smaller on the left, with a child range before, between, and after them. A black node without a red child forms a group on its own. The red-link rules limit the size of each group. Check black height independently. Each black node starts a group, so equal black counts put all the leaves of the reconstructed 2–3 tree at the same depth.

A new red link can temporarily lean right or extend another red link. A rotation can put the middle key above two red children, ready for a color change that splits the group. The full set of rules applies again when the update returns.

### Why can a rotation keep the keys in order?

When a right child moves up, its left subtree holds keys greater than the old root and smaller than the new root. Reattach that subtree on the old root’s right, and both comparisons still lead to it. A right rotation moves the left child’s right subtree to the old root’s left for the same reason. The promoted node inherits the incoming color, so the subtree still meets its parent in the same way.

### What does the caller need before it joins the children?

The left child is black and has no red left child of its own. Compare paths starting just below the current node. On the left every path has to pass through that black child. If the right child were missing, the right path would end immediately, without passing through any black child. Both paths share everything above this point, so their black counts could never agree. The right sibling must exist. Its incoming link is black because at this point a red link could only lean left. Both children can now be colored red for the join.

### What happens to black height when the root gives up its separator?

At a black root, the join leaves the root black and turns both black children red. Every path passes through exactly one of those children, so each path loses one black node. The left and right sides still agree. If the joined group stays together after deletion, that drop is the lost level of the 2–3 tree. Farther down, a join at a red parent turns that parent black, making up for the black child each path loses.

A borrow or a later split can instead leave a red key at the root. Coloring that root black adds one to every path and restores the level. If the tree has become empty, there is no root to recolor.

## Coding plan

### Where do we store the tree and its root?

Keep each key, its child indices, and its incoming color in a slot of `nodes`. The array and its allocation count `size` are global. The caller provides a separate integer for its root and initializes it to `-1`. If the caller starts two trees with separate empty roots, each root leads to its own keys, but all insertions take slots from the same pool and count toward the same `CAP`. Pass the address of the chosen root to `add_val` or `delete_min`. Both functions return `void`.

### When do we use another array position?

Follow the comparisons in `add_at` and stop on an equal key. At a missing link, ask `new_node` for a red node and store the returned index there. Each successful allocation advances `size`. Reusing unlinked slots would require keeping track of them, for instance with a free list. Here each allocation takes the next unused slot at `size`.

When `size` reaches `CAP`, `new_node` returns `-1` before writing to the array. The caller stores it in the link where the search stopped. That link was already `-1`. Every existing key and link stays in place, so `fix_up` has nothing to repair on the way back. The public insertion function returns `void`, so the caller receives no success or failure result.

### In what order should we test for repairs?

Consider a red left child whose new key has just attached on its right. In the child’s call, only its right link is red, so `fix_up` rotates left. The middle key rises in that subtree and the smaller key hangs from it on the left.

Return to the parent’s call. It now sees consecutive red left links and rotates right. The middle key comes to the top with two red children. The final `if` in this same call sees them and invokes `eject_middle`. An `else if` after the right-rotation test would skip the split. Testing for the split only before that rotation would miss the two red children it exposes. The outer call finishes by coloring the surviving root black.

### What should a check of our own observe?

Start with a prediction about a completed insertion. If a rotation will move the subtree between two keys, record that subtree’s root index and name the child field that should receive it. After the insertion, assert that the field contains the recorded index.

To check black height, stop at a missing link before indexing the array. An empty tree has a count of zero. At every existing node, compare the counts returned by its left and right children. They must agree. Return that common count for a red node and add one for a black node. Comparing at every branch checks every route and counts a nonempty black root exactly once. Check the settled colors and key order after the public call returns.

### Which link should minimum deletion follow after a repair?

In `delete_min_at`, clear the incoming link when the current node has no left child. Otherwise prepare the left child if it needs a key. During a borrow, the rotation writes the promoted key’s index through `ptr`. The address in `ptr` stays fixed, but the index stored at that address changes.

A local index saved before the borrow would still identify the old separator, which is now the new root’s left child. Following the saved node’s left field would skip that child and the repairs due there. Read `*ptr` again and pass `&nodes[*ptr].left` to the recursive call. Call `fix_up` on return. The outer `delete_min` checks for an empty tree before the descent and again before coloring the root.

## New C syntax explained

### What does the integer in a child field tell us?

Read `nodes[*ptr]` from the inside out. Suppose a parent calls the function with `&nodes[i].left`.

| Expression | What we have in this call |
|---|---|
| `ptr` | The address of the parent’s `left` field, a place that holds an integer. |
| `*ptr` | The integer currently in that field. If a child exists, this is its array index. |
| `nodes[*ptr]` | The child’s actual record at that index, with its key, color, and child fields. |

If the stored index is `-1`, stop after reading the integer. There is no child record to look up. At the top of the tree the same steps start with `&root`, the address of the caller’s root variable.

### Which place in memory changes when we write through `ptr`?

At the top of the tree the caller passes `&root`. In a left subtree it can pass `&nodes[i].left`. In both calls `ptr` points to the integer that leads into the subtree, and `*ptr` reads its current index. When a rotation writes `*ptr = r`, the caller will reach slot `r` on its next visit. The keys stay in their original array slots. At the minimum leaf, `*ptr = -1` writes to that same kind of integer. It cuts the link while the old leaf’s data stays in the pool.

### When is it safe to look a grandchild up by index?

In `red_l(ptr) && red_ll(ptr)`, C evaluates the left operand first. It calls `red_ll` only when the left child exists and is red, so that helper can safely read the child’s own left link. During deletion, `black_l(ptr) && !red_ll(ptr)` also checks that the left child exists before looking farther. Both `is_red` and `is_black` return false for a missing link.

### Which index does the allocator keep when it advances the count?

In `int i = size++`, `i` receives the value of `size` before the increment. That value selects the slot to initialize. The updated `size` points past the allocated slots, even when earlier nodes have been unlinked.

## C code

### Store and insert keys

#### Allocate a slot for a new key

```c
enum { CAP = 100 };

struct Rbtree_Node {
	int data;
	int left;
	int right;
	int red;
};

struct Rbtree_Node nodes[CAP];
int size = 0;

/* Each allocation takes a fresh slot, including after a deletion. */
int new_node(int val) {
	if (size == CAP) {
		return -1;
	}
	int i = size++;
	nodes[i].data = val;
	nodes[i].left = -1;
	nodes[i].right = -1;
	nodes[i].red = 1;
	return i;
}
```

#### Read the colors of the child links

```c
int is_red(int i) {
	return i != -1 && nodes[i].red;
}

int red_l(int *ptr) {
	return is_red(nodes[*ptr].left);
}

int red_r(int *ptr) {
	return is_red(nodes[*ptr].right);
}

/* The caller has checked that the left child exists. */
int red_ll(int *ptr) {
	return red_l(&nodes[*ptr].left);
}

/* The caller has checked that the right child exists. */
int red_rl(int *ptr) {
	return red_l(&nodes[*ptr].right);
}
```

#### Rotate through the incoming link

```c
void rotate_left(int *ptr) {
	int i = *ptr;
	int r = nodes[i].right;
	/* Keep the subtree whose keys lie between i and r. */
	int rl = nodes[r].left;
	nodes[r].left = i;
	nodes[i].right = rl;
	nodes[r].red = nodes[i].red;
	nodes[i].red = 1;
	*ptr = r;
}

void rotate_right(int *ptr) {
	int i = *ptr;
	int l = nodes[i].left;
	int lr = nodes[l].right;
	nodes[l].right = i;
	nodes[i].left = lr;
	nodes[l].red = nodes[i].red;
	nodes[i].red = 1;
	*ptr = l;
}
```

#### Split a group and repair its links

```c
/* Both children are red. Recoloring sends the middle key up. */
void eject_middle(int *ptr) {
	int i = *ptr;
	int l = nodes[i].left;
	int r = nodes[i].right;
	nodes[i].red = 1;
	nodes[l].red = 0;
	nodes[r].red = 0;
}

/* A rotation replaces *ptr. Each test reads the current root. */
void fix_up(int *ptr) {
	if (red_r(ptr) && !red_l(ptr)) {
		rotate_left(ptr);
	}

	if (red_l(ptr) && red_ll(ptr)) {
		rotate_right(ptr);
	}

	if (red_l(ptr) && red_r(ptr)) {
		eject_middle(ptr);
	}
}
```

#### Follow the search path and insert the key

```c
void add_at(int *ptr, int val) {
	int i = *ptr;

	if (i == -1) {
		/* When the pool is full, new_node returns the empty link. */
		*ptr = new_node(val);
		return;
	}

	if (val == nodes[i].data) {
		return;
	} else if (val < nodes[i].data) {
		add_at(&nodes[i].left, val);
	} else {
		add_at(&nodes[i].right, val);
	}

	fix_up(ptr);
}

void add_val(int *root, int val) {
	add_at(root, val);

	if (*root == -1) {
		return;
	}

	nodes[*root].red = 0;
}
```

### Remove the minimum

#### Prepare the left child

```c
int is_black(int i) {
	return i != -1 && !nodes[i].red;
}

int black_l(int *ptr) {
	return is_black(nodes[*ptr].left);
}

/* Both children exist. Bring their parent's separator down. */
void merge_to_children(int *ptr) {
	int i = *ptr;
	int l = nodes[i].left;
	int r = nodes[i].right;
	nodes[i].red = 0;
	nodes[l].red = 1;
	nodes[r].red = 1;
}
```

#### Remove the minimum and repair the path

```c
void delete_min_at(int *ptr) {
	if (nodes[*ptr].left == -1) {
		*ptr = -1;
		return;
	}

	if (black_l(ptr) && !red_ll(ptr)) {
		merge_to_children(ptr);

		if (red_rl(ptr)) {
			/* Bring the right sibling's nearer key to the top. */
			rotate_right(&nodes[*ptr].right);
			rotate_left(ptr);
			eject_middle(ptr);
		}
	}

	/* A borrow may have changed which node holds the left link. */
	delete_min_at(&nodes[*ptr].left);
	fix_up(ptr);
}

void delete_min(int *root) {
	if (*root == -1) {
		return;
	}

	delete_min_at(root);

	if (*root == -1) {
		return;
	}

	nodes[*root].red = 0;
}
```

### Check your understanding

- The leftmost child needs a key and its right sibling can lend one. After the rotation at the sibling, which key is the old separator’s right child? Where will the old separator end up after the borrow?
- Two search paths cross the same number of 2–3 nodes. How can one visit more binary nodes, and what limits the extra visits?
- A rotation receives `&nodes[i].left`. When it writes `*ptr = r`, which field changes? Where do the keys stay?
- A full pool loses its minimum. Why does the next insertion of a new key still fail, and why can a search still find the other keys?

To check your reasoning, follow the sibling’s smaller key up and the old separator down to the left group. For the path length, pair each red step with the black node that preceded it. For the pointer, substitute the caller’s field for `*ptr`. For the full pool, compare `size` before and after the deletion.

Draw the tree as you insert keys in descending order. Then remove the minimum. Before each repair, predict which key will move or which links will change color. Check your final drawing by counting the black nodes along every path to a missing child.
