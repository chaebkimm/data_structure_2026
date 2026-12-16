# Chapter 13. Left-leaning red-black trees

Insert data from largest to smallest into an empty binary search tree. Every comparison sends the new data item left, so each data item after the first becomes the left child of the previous minimum. The tree is now a line. Finding the minimum means visiting every node. We will let a node hold data side by side, then see how a binary tree can keep those data together as we insert data and remove the minimum.

## Thinking logically

### Where can we put the next smallest data?

A node in a 2-3 tree can hold two data items side by side in sorted order. A node with one data item can have 2 children and a node with two data items can have 3 children. A new smallest data item still belongs in the leftmost leaf. If that leaf holds one data item, put the new data item beside it on the left. The leaf is now full, and the path to the minimum stays the same length.

### How do we choose a child when a node holds more than one data item?

Check for a match among the data in the current node. A target smaller than the first data goes to the leftmost child. A target larger than the last goes to the rightmost child. If it lies between two data items, take the child between them. Only that child covers the target’s range. At a leaf we can finish the search there, whether we find a match or a place for a new data item.

### How does a new data item join a 2-3 tree?

Follow the search path to a leaf and put the new data item in that leaf. Then follow the path back up and fix any node that has three data items.

### Where does the middle data go when a leaf has three data items?

When the leaf already holds a pair of data items, put the incoming data in order with the pair. The middle data rises to the parent, and the smaller and larger data stay behind in neighboring leaves. The parent used to have one link to the whole range. It now has a link to each leaf, one on either side of the promoted data. A search for that data ends in the parent.

### When does a split make the tree taller?

A parent with room takes the promoted data. If the parent is full, split it too. Its children already cover consecutive ranges, so keep the children smaller than the promoted data together on the left and those greater than it together on the right. Each subtree keeps its depth. If the root splits, the middle data needs a new root above both pieces. Only then does every leaf move down a level together.

### If new data keep arriving on the left, what changes on the right?

A split below the root gives the parent another child in a range it already covered. A search on the far right can follow exactly the path it took before. A root split gives that search a new first step, just as it does on the left. The tree can have more data in one branch than another while every leaf is still equally far from the root.

### How can binary links keep the data of a 2-3 node together?

A data item that sits alone can occupy one binary node. For data that sit side by side, put the larger one above the smaller one and color the link to its left child red. A search for a data item between them goes left from the larger data, then right from the smaller one. That path reaches the child whose range lies between the two data items.

Every other link is black. A node is called red or black after the link that comes into it. The root has no such link, so it is black.

### How do binary links represent adding a new data item?

Since a new data item is added to a leaf 2-3 node, in the binary tree the new node becomes a red child of one of that 2-3 leaf's nodes.

### What happens if a new data item makes a red link lean right?

Attach the new data item by a red link so it joins the 2-3 leaf node. If only the right link is red, rotate left to bring the larger data up. The smaller data becomes its red left child. Both data items still belong to the same 2-3 node, and the larger one takes the incoming color that the smaller one had.

### What happens if a new data item gives its parent red links on both sides?

A 2-3 leaf node can have three data items after the addition. In that case, that node should eject its middle data item to its parent. When the middle data item has a red link on each side, we can simply flip the colors of all three data items: the two red ones turn black and the middle one turns red. As a result, the middle data item belongs to the parent 2-3 node, and the original 2-3 node is split into left and right. If the middle data item is the root, it has no parent to join, so color it black again.

### What happens if a new data item is added below a red node?

This is another case in which a 2-3 leaf node has three data items after the addition. The largest data item is at the root of the subtree now. Our goal is to make the middle data item the root of the subtree so that we can eject it to the parent 2-3 node. If the new data item is the left child of its parent, we rotate right at the largest data item to let the middle data item be the root. If the new data item is the right child of its parent, we first rotate left at the parent to reach the same situation. The middle data item then has a red link on each side, and we flip the colors as before.

### How do we delete a data item from a leaf 2-3 node with two data items?

In a leaf 2-3 node with two data items, we can simply delete one of them. In the binary tree, we rotate the node if necessary so that the data item to be deleted is the red child. Then remove the link from its parent.

### How do we delete a data item from a leaf 2-3 node with a single data item?

To delete the only data item from a leaf 2-3 node, we first need to give that node more than one data item. We can do that by taking a data item from the parent 2-3 node and merging it with the node and its nearest sibling. For the parent 2-3 node to be able to give up a data item, it must have more than one data item too. Hence, while coming down from the root to find the data item to delete, we make sure that the node we are about to visit has more than one data item. Only the root may give up its last data item, and the tree can then become one level shorter.

### What if the nearest sibling had two data items before the merge?

Merging with that sibling makes a node with four data items. We eject the sibling's nearer data item to the parent 2-3 node to split the merged node. As a result, we have borrowed a data item from the sibling to replace the one taken from the parent 2-3 node. The 2-3 node to visit still has two data items.

### What is left to do after addition or removal of a data item?

Addition of a data item can produce a 2-3 node with three data items. A merge with a one-item sibling makes a node with three data items, so a removal can leave such nodes on the way down from the root. We fix the nodes on the way back to the root.

## Calculating efficiency

### How many levels can a search visit?

Each internal node of the 2-3 tree has at least two children. Because all leaves have the same depth, each additional level at least doubles the minimum number of leaves. Every leaf holds at least one data item, so the tree has at least as many data items as leaves. A tree with n data items can therefore have only O(log n) levels.

Now count the data items along a search path. Enter a 2-3 node and check the one or two data items in the node. The next step must enter a new 2-3 node or end at a missing link. Even a path that checks every data item of each 2-3 node checks at most twice as many data items as there are 2-3 nodes on the path. Its worst-case search time is still O(log n).

### How much work does a fix add along that path?

After either insertion or removal, there can be nodes that have three data items. On the way back to the root, eject the middle data item to the parent node and split the rest into a left and a right node, so that every node has one or two data items again. At each level, only a bounded number of operations are needed for this. Both fixes therefore take O(log n) time in the worst case.

### How much work does a preparation add along that path?

When removing a data item, on the way down from the root, the node to visit is always prepared to have two or three data items. At each level, only a bounded number of operations are needed for this, so the preparation takes O(log n) time in the worst case.

## Glossary

### 2-3 tree

A balanced search tree whose nodes are 2-nodes or 3-nodes and whose leaves all have the same depth.

### 2-node

A node that holds one data item and, when internal, has a child on either side of that data. The number in each name counts children.

### 3-node

A node that holds two ordered data items and, when internal, has three children. The middle child holds the data between the two.

### 4-node

A temporary node of three ordered data items. It can form when a full node accepts another data item or when two 2-nodes merge around a separator.

### 5-node

A temporary node of four ordered data items. It can form during minimum deletion when a 2-node merges with its separator and a sibling that has a spare data item.

### Separator

A data item in an internal node that divides the data ranges of adjacent children.

### Split

To send a middle data item up and separate the data and children on either side into 2-3 nodes of their own.

### Borrow

To move a spare data item from an adjacent sibling through the parent. The child receives the old separator, and the sibling supplies the new one.

### Merge

To combine adjacent children and the separator between them into a single node.

### Left-leaning red-black tree (LLRB)

A binary search tree that represents a 2-3 tree using one binary node per data item and a red left link between the data of a 3-node.

### Red link

A link joining two data items in the same 2-3 node. The child stores the color of its incoming link.

### Black link

A link from a data item in one 2-3 node to a child in a different 2-3 node.

### Black height

In this chapter, the number of black nodes on a path from the root to a missing child. The count includes the black root and excludes the missing child.

### Rotation

A change of subtree root that raises a child and reconnects the subtree between the two data items to preserve their order.

### Color flip

A change to the colors of a node and its children that splits or merges 2-3 nodes while keeping the binary links in place.

## Invariant

An empty tree has no root. In either representation, every node in a nonempty tree is reachable by exactly one path from the root.

### What must hold in a 2-3 tree?

- **Data.** Every node, including the root, holds one or two data items in increasing order. Each stored data item occurs once in the tree.
- **Children.** A leaf has no children. An internal node with one data item has exactly two children. An internal node with two data items has exactly three.
- **Search ranges.** Every data item in the leftmost child’s subtree is smaller than the first data in the parent. Every data item in the rightmost child’s subtree is larger than the last. When there is a middle child, every data item in its subtree lies strictly between the parent’s data. These bounds apply all the way down each subtree.
- **Depth.** All leaves are the same distance from the root. The root itself may be the only leaf.

### How can a 2-3 tree change height and still satisfy those rules?

A split below the root leaves the two pieces at the original depth. A split at the root adds a new root above both pieces, so every leaf gains a level together. During deletion, if the root gives up its last separator and its merged child fits in a single node after repair, that child becomes the root. Every leaf then loses a level together. A 4-node or 5-node may form while data move, but each node must fit in an ordinary 2-node or 3-node when the update returns.

### What must hold in a left-leaning red-black tree?

- **Binary search order.** Each binary node stores one data item. Every data item in its left subtree is strictly smaller and every data item in its right subtree is strictly larger.
- **Root color.** A nonempty tree has a black root.
- **Link direction.** Every red link goes to a left child.
- **Adjacent colors.** A red node has no red child. A path can never take two red links in succession.
- **Black height.** Every path from the root to a missing child contains the same number of black nodes. Include the black root and stop before the missing child. For an empty tree the count is zero.

### Which normal representations of a 2-3 node exist?

In the normal state, when no update is in progress, a 2-node is represented by a black node with no red children. A 3-node is represented by a black node whose only red child is its left child. No other red link touches that pair. Each black node starts a 2-3 node, so equal black counts put all the leaves of the 2-3 tree at the same depth.

### Which temporary representations of a 2-3 node exist during an insertion?

A red link can be attached to a 2-3 node in the normal state. If a red link is attached to the left of a 2-node, we have a 3-node in the normal state. If a red link is attached to the right of a 2-node, we have a right-leaning 3-node.

If a red link is attached to the left of the red left child of a 3-node, we have a left-leaning 4-node, with two red left links in a row. If a red link is attached to the right of the red left child of a 3-node, we have a zigzag 4-node. If a red link is attached to the right of the black parent of a 3-node, we have a balanced 4-node, with its middle data item on top.

### Why can a rotation keep the data in order?

When a right child moves up, its left subtree holds data greater than the old root and smaller than the new root. Reattach that subtree on the old root’s right, and both comparisons still lead to it. A right rotation moves the left child’s right subtree to the old root’s left for the same reason. The promoted node inherits the incoming color, so the subtree still meets its parent in the same way.

### How do we turn each temporary representation back into a normal one?

For a right-leaning 3-node, rotating left at the top makes it a normal 3-node. For a balanced 4-node, we can flip the colors to split it. For a left-leaning 4-node, rotating right at the top makes it a balanced 4-node, which we can handle. For a zigzag 4-node, we can rotate left at the elbow, the red left child, to make it a left-leaning 4-node, which we can handle. The split attaches a red link to the parent 2-3 node, so the same cases can repeat one level up.

## Coding plan

### Which red links do we need to check?

We need to check red links when we fix the tree. To check for a red link that leans right, we check if the right child is red and the left child is not. To check for a left-leaning 4-node, where the largest data item is on top, we check if the left child is red and the left child of the left child is red too. To check for a 4-node with its middle data item on top, we check if both children are red.

### What happens when we rotate part of a 2-3 node left?

When part of a 2-3 node leans right, meaning the smaller data item is the parent of the larger data item, we can rotate left to lean it left. Then the larger data item becomes the parent, and the smaller data item becomes its left child. The original left child of the larger data item becomes the right child of the smaller data item. The left child of the smaller data item and the right child of the larger data item stay the same. The larger data item takes the color the smaller one had, and the smaller one is colored red.

### What happens when we rotate part of a 2-3 node right?

When part of a 2-3 node leans left, meaning the larger data item is the parent of the smaller data item, we can rotate right to lean it right. Then the smaller data item becomes the parent, and the larger data item becomes its right child. The original right child of the smaller data item becomes the left child of the larger data item. The right child of the larger data item and the left child of the smaller data item stay the same. The smaller data item takes the color the larger one had, and the larger one is colored red.

### What happens when we eject a data item to the parent 2-3 node?

The data item on top has a red child on each side. No child link changes. Only the colors flip: the data item on top turns red and its two children turn black.

### In what order should we test for repairs?

Consider a red left child whose new data item has just attached on its right. In the child’s call, only its right link is red, so `fix_up` rotates left. The middle data rises in that subtree and the smaller data hangs from it on the left.

Return to the parent’s call. It now sees consecutive red left links and rotates right. The middle data comes to the top with two red children. The final `if` in this same call sees them and invokes `eject_middle`. An `else if` after the right-rotation test would skip the split. Testing for the split only before that rotation would miss the two red children it exposes. The outer call finishes by coloring the surviving root black.

## New C syntax explained

### What does the integer in a child field tell us?

Read `nodes[*ptr]` from the inside out. Suppose a parent calls the function with `&nodes[i].left`.

| Expression | What we have in this call |
|---|---|
| `ptr` | The address of the parent’s `left` field, a place that holds an integer. |
| `*ptr` | The integer currently in that field. If a child exists, this is its array index. |
| `nodes[*ptr]` | The child’s actual record at that index, with its data, color, and child fields. |

If the stored index is `-1`, stop after reading the integer. There is no child record to look up. At the top of the tree the same steps start with `&root`, the address of the caller’s root variable.

### Which place in memory changes when we write through `ptr`?

At the top of the tree the caller passes `&root`. In a left subtree it can pass `&nodes[i].left`. In both calls `ptr` points to the integer that leads into the subtree, and `*ptr` reads its current index. When a rotation writes `*ptr = r`, the caller will reach slot `r` on its next visit. The data stay in their original array slots. At a missing link, `*ptr = new_node(val)` writes to that same kind of integer and attaches the new node.

## C code

### Store and insert data

#### Allocate a slot for a new data item

```c
enum { CAP = 100 };

struct Rbtree_Node {
    int data;
    int left;
    int right;
    int red;                       // Red means same 2-3 node with parent.
};

/* Nodes array to store the tree nodes */
struct Rbtree_Node nodes[CAP];
int size = 0;

/* New node always added into 2-3 leaf node */
int new_node(int val) {
    if (size == CAP) { return -1; }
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
/* Check if i is a red node */
int is_red(int i) {
    return i != -1 && nodes[i].red;
}

/* Check if l is a red node, assume ptr is valid */
int red_l(int *ptr) {
    return is_red(nodes[*ptr].left);
}

/* Check if r is a red node, assume ptr is valid */
int red_r(int *ptr) {
    return is_red(nodes[*ptr].right);
}

/* Check if ll is a red node, assume ptr is valid and has left child */
int red_ll(int *ptr) {
    return red_l(&nodes[*ptr].left);
}
```

#### Rotate through the incoming link

```c
/*
 * Rotate left, with no test: the red right child r becomes the top and
 * i becomes its red left child. r must exist. r takes i's color, so the
 * node above sees no change. The caller decides when to rotate.
 */
void rotate_left(int *ptr) {
    int i = *ptr;
    int r = nodes[i].right;
    int rl = nodes[r].left;
    *ptr = r;
    nodes[r].left = i;
    nodes[i].right = rl;
    nodes[r].red = nodes[i].red;
    nodes[i].red = 1;
}

/*
 * Rotate right, with no test: the mirror image. The red left child l
 * becomes the top and i becomes its red right child. l must exist.
 */
void rotate_right(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int lr = nodes[l].right;
    *ptr = l;
    nodes[l].right = i;
    nodes[i].left = lr;
    nodes[l].red = nodes[i].red;
    nodes[i].red = 1;
}
```

#### Split a 2-3 node and repair its links

```c
/*
 * Eject middle: both children are red. That is three data items in one
 * node, more than a 2-3 node may hold, so split it. The children
 * turn black (two separate nodes) and i turns red (the middle data item
 * moves up into the parent's node). No link changes, and the number
 * of black nodes on every path stays the same.
 */
void eject_middle(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;
    nodes[i].red = 1;
    nodes[l].red = 0;
    nodes[r].red = 0;
}

/*
 * Coming back up: three repairs, always in this order. Each one tests
 * for its own case and leaves the subtree alone otherwise. A rotation
 * writes the new top back through ptr, so the next repair starts from
 * the right node.
 */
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

#### Follow the search path and insert the data

```c
/* Add a data item to the llrb subtree */
void add_at(int *ptr, int val) {
    int i = *ptr;

    /* If the current node is empty, save a new node to the address */
    if (i == -1) {
        *ptr = new_node(val);
        return;
    }

    if (val == nodes[i].data) {
        /* Not add duplicate data item */
        return;
    } else if (val < nodes[i].data) {
        /* Recursion to the left child */
        add_at(&nodes[i].left, val);
    } else {
        /* Recursion to the right child */
        add_at(&nodes[i].right, val);
    }

    /* Fix invariant */
    fix_up(ptr);
}

/* Add a data item to the llrb tree */
void add_val(int *root, int val) {
    /* Add a data item with recursion */
    add_at(root, val);

    /* New node might fail on an empty tree, so root could still be -1 */
    if (*root == -1) { return; }

    /* Root could become red during fix */
    nodes[*root].red = 0;
}
```
