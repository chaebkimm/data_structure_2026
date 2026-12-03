/*
 * Left-leaning red-black tree: insert, delete-min and delete.
 *
 * It is a 2-3 tree stored as a binary search tree. A red node shares one
 * 2-3 node with its parent:
 *   - a black node with no red child     = a 2-node (one key)
 *   - a black node with a red left child = a 3-node (two keys)
 * While add(), delete_min() or delete() is running, a node may briefly
 * grow to a 4-node (three keys) or a 5-node (four keys), and a 3-node
 * may lean right. All of that is gone again before the call returns.
 *
 * Rules that hold after every add(), delete_min() and delete():
 *   1. A red node is always a left child (the tree "leans left").
 *   2. A red node never has a red child.
 *   3. Every path from the root down to an empty link passes the same
 *      number of black nodes.
 *   4. The root is black.
 * Together they keep the height at or below 2 * log2(n + 1).
 *
 * Nodes live in a fixed array and refer to each other by index instead
 * of by pointer. Index -1 means "no node".
 *
 * Functions that can change the top of a subtree take the address of
 * the link that leads to it, so a rotation can rewrite that link.
 *
 * A node's color is the color of the link from its parent, so "red
 * node" and "red link" mean the same thing.
 */

enum { CAP = 12 };              /* the most nodes the pool can hold */

struct Rbtree_Node {
    int data;                   /* the key */
    int left;                   /* index of the left child, or -1 */
    int right;                  /* index of the right child, or -1 */
    int is_red;                 /* color of the link from the parent:
                                   1 = red, 0 = black */
};

struct Rbtree_Node nodes[CAP];  /* the node pool */
int nodes_size = 0;             /* slots used so far = next free index */

/*
 * Take the next free slot in nodes[] and fill it in. A new node is red:
 * it joins the 2-3 node above it.
 * Returns the new node's index, or -1 if the pool is full.
 *
 * Slots are never reused. A node removed by delete_min() or delete()
 * keeps its slot, so the pool is full after CAP successful adds in total.
 */
int new_node(int val, int l, int r) {
    if (nodes_size == CAP) { return -1; }
    int i = nodes_size++;             // use slot i, then advance the counter
    nodes[i].data = val;
    nodes[i].left = l;
    nodes[i].right = r;
    nodes[i].is_red = 1;              // new nodes start out red
    return i;
}

/*
 * Is node i red? An empty link (-1) counts as black. The i != -1 test
 * comes first, so nodes[-1] is never read.
 */
int is_red_node(int i) {
    return i != -1 && nodes[i].is_red;
}

/*
 * Rotations are only called on a red child, so the two keys stay in one
 * 2-3 node and the red link just changes direction.
 */

/*
 * Rotate left, with no test: the red right child r becomes the top and
 * i becomes its red left child. r must exist. r takes i's color, so the
 * node above sees no change. The callers decide when to rotate.
 *
 *        i (some color)         r (same color)
 *       / \                    / \
 *      l   r (red)  =>  (red) i   rr
 *         / \                / \
 *        rl  rr             l   rl
 */
void rotate_left(int *ptr) {
    int i = *ptr;
    int r = nodes[i].right;
    int rl = nodes[r].left;             /* the keys between i and r */
    nodes[r].left = i;                  /* i goes under r ... */
    nodes[i].right = rl;                /* ... and gets rl */
    nodes[r].is_red = nodes[i].is_red;  /* r takes i's color */
    nodes[i].is_red = 1;                /* i becomes red */
    *ptr = r;                           /* the link to i now leads to r */
}

/*
 * Rotate right, with no test: the mirror image. The red left child l
 * becomes the top and i becomes its red right child. l must exist.
 *
 *              i (some color)       l (same color)
 *             / \                  / \
 *      (red) l   r    =>         ll   i (red)
 *           / \                      / \
 *          ll  lr                   lr  r
 */
void rotate_right(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int lr = nodes[l].right;            /* the keys between l and i */
    nodes[l].right = i;                 /* i goes under l ... */
    nodes[i].left = lr;                 /* ... and gets lr */
    nodes[l].is_red = nodes[i].is_red;  /* l takes i's color */
    nodes[i].is_red = 1;                /* i becomes red */
    *ptr = l;                           /* the link to i now leads to l */
}

/*
 * Lean left: when the 3-node (i-r) or 4-node (i-r-parent) is leaning
 * right, rotate it to lean left.
 *
 *        i
 *       / \                      good to go
 *      l   r (black or none)
 *      
 *              i
 *             / \                good to go
 *      (red) l   r (red)
 *
 *                        i (some color)                 r (same color)
 *                       / \                            / \
 *      (black or none) l   r (red)      =>      (red) i   rr
 *                         / \                        / \
 *                        rl  rr     (black or none) l   rl
 *
 * Same two keys in the same 2-3 node, now leaning left. r takes i's
 * color, so the node above sees no change. The !is_red_node(l) test
 * skips the case of two red children: eject_middle handles that one
 * without rotating.
 */
void lean_left(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;
    if (is_red_node(r) && !is_red_node(l)) {
        rotate_left(ptr);       /* *ptr changes only when we rotate */
    }
}

/*
 * Balance 4-node: when the 4-node (ll-l-i) is leaning left, rotate to balance.
 *
 *              i
 *             / \     good to go
 *    (black) l   r
 *
 *              i
 *             / \
 *      (red) l   r   good to go
 *           / \
 *  (black) ll  lr
 *
 *
 *              i (should be black) l (should be black)
 *             / \                 / \
 *      (red) l   r    =>   (red) ll  i (red)
 *           / \                     / \
 *    (red) ll  lr                  lr  r
 *
 * l, the middle of the three keys, becomes the top. Both of its
 * children are now red, so eject_middle always follows.
 */
void balance_4node(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    if (is_red_node(l)) {         /* l is red, so it exists: nodes[l] is safe */
        int ll = nodes[l].left;
        if (is_red_node(ll)) {
            rotate_right(ptr);  /* *ptr changes only when we rotate */
        }
    }
}

/*
 * Eject middle: both children are red. That is three keys in one
 * node, one more than a 2-3 node may hold, so split it. The children
 * turn black (two separate nodes) and i turns red (the middle key
 * moves up into the parent's node). No link changes, and the number
 * of black nodes on every path stays the same. If i turning red
 * breaks rule 1 or 2 one level up, the caller's own three checks
 * repair it.
 *
 *              i (black)                  i (red)
 *             / \                        / \
 *      (red) l   r (red)   =>   (black) l   r (black)
 */
void eject_middle(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;

    /*
     * When both children are red, i is always black, so the first test
     * is only a safeguard.
     */
    if (!is_red_node(i) && is_red_node(l) && is_red_node(r)) {
        nodes[i].is_red = 1;
        nodes[l].is_red = 0;
        nodes[r].is_red = 0;
    }
}

/*
 * Coming back up: three repairs, always in this order. Each one tests
 * for its own case and leaves the subtree alone otherwise. A rotation
 * writes the new top back through ptr, so the next repair starts from
 * the right node.
 *
 *
 *      (black) i
 *             / \
 *    (black) l   r (black or none)     good to go
 *
 *
 *              (black) i
 *                     / \
 *              (red) l   r (black or none)    good to go
 *                   / \
 *  (black or none) ll  lr
 *
 *
 *                   i (some color)                 r (same color)
 *                  / \                            / \
 * (black or none) l   r (red)      =>      (red) i   rr
 *                    / \                        / \
 *                   rl  rr     (black or none) l   rl
 *
 *
 *      (black) i              (red) l
 *             / \                  / \
 *      (red) l   r    =>  (black) ll  i (black)
 *           / \                      / \
 *    (red) ll  lr                   lr  r
 *
 *
 *      (black) i                  (red) i
 *             / \                      / \
 *      (red) l   r (red)   => (black) l   r (black)
 *           / \                      / \
 *          ll  lr                   ll  lr
 */
void fix_up(int *ptr) {
    /*
     * Lean left: when the 3-node (i-r) or 4-node (i-r-parent) is leaning
     * right, rotate it to lean left.
     *
     *                   i (some color)                 r (same color)
     *                  / \                            / \
     * (black or none) l   r (red)      =>      (red) i   rr
     *                    / \                        / \
     *                   rl  rr     (black or none) l   rl
     *
     * A right-leaning red link is fixed to lean left.
     */
    lean_left(ptr);

    /*
     * Balance 4-node: when the 4-node (ll-l-i) is leaning left, rotate to
     * balance.
     *
     *      (black) i           (black) l
     *             / \                 / \
     *      (red) l   r    =>   (red) ll  i (red)
     *           / \                     / \
     *    (red) ll  lr                  lr  r
     *
     * A left-leaning 4-node is fixed to be balanced.
     */
    balance_4node(ptr);

    /*
     * Eject middle: split the 4-node by passing a red link up the tree.
     *
     *              i (black)                  i (red)
     *             / \          =>            / \
     *      (red) l   r (red)        (black) l   r (black)
     *
     * A balanced 4-node becomes two separate 2-nodes, and the middle key
     * moves up into the parent's node.
     */
    eject_middle(ptr);
}

/*
 * Adds val to the subtree whose top is the node *ptr leads to. A rotation
 * can change the top, so the new top is written back through ptr.
 */
void add_at(int *ptr, int val) {
    /* Going down: a plain binary search tree insert. */
    int i = *ptr;
    if (i == -1) {
        *ptr = new_node(val, -1, -1);   /* empty link: new red node goes here */
        return;
    }
    if (val == nodes[i].data) {
        return;                 /* already in the tree: change nothing */
    }

    if (val < nodes[i].data) {
        add_at(&nodes[i].left, val);
    } else {
        add_at(&nodes[i].right, val);
    }

    fix_up(ptr);                  /* repair any violations of rules 1-3 */
}

/*
 * Adds val to the tree and returns nothing. A rotation can change the
 * root, so the root index is updated through root_ptr. Start with
 * root = -1 (an empty tree) and always call it as
 *     add(&root, val);
 */
void add(int *root_ptr, int val) {
    add_at(root_ptr, val);
    if (*root_ptr != -1) {           /* -1: an empty tree and a full pool */
        nodes[*root_ptr].is_red = 0; /* rule 4. When eject_middle has just
                                        turned the root red, this is the tree
                                        growing one level. */
    }
}

/*
 * Delete minimum: the smallest key is at the bottom of the left spine,
 * so start at the root and keep stepping left.
 *
 * Removing a key that sits alone in a 2-node would shorten that path by
 * one black node and break rule 3. So before each step down, make sure
 * the node we step into has a spare key:
 *   - The left child is not a 2-node: just step down.
 *   - The left child is a 2-node: merge this node's key with both
 *     children. If the right child was a 3-node, that makes a 5-node:
 *     split it, which leaves the left child as a 3-node.
 * At the bottom, the smallest key shares its node with another key (or
 * is the last key in the tree), so removing it keeps rule 3. On the way
 * back up, fix_up repairs what the merges left behind: right-leaning
 * red links and 4-nodes.
 */

/*
 * Is node i a real black node? An empty link (-1) gives 0 here, just as
 * it does in is_red_node, so use this only where "exists and is black" is
 * what you mean. The i != -1 test comes first, so nodes[-1] is never read.
 */
int is_black_node(int i) {
    return i != -1 && !nodes[i].is_red;
}

/*
 * Merge: i's key comes down and joins both children in one node.
 * Only called when both children exist and are black:
 *   - prepare_left: a black left child forces a black right sibling
 *     (rules 1 and 3).
 *   - prepare_right: a black right child forces a left sibling (rule 3),
 *     and lean_right has run first, so that sibling is black too.
 *
 *                i (root or red)             i (black)
 *               / \             =>          / \
 *      (black) l   r (black)         (red) l   r (red)
 *
 */
void merge_to_children(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;
    nodes[i].is_red = 0;
    nodes[l].is_red = 1;
    nodes[r].is_red = 1;
}

/*
 * Only called right after merge_to_children, so both children exist and
 * are red. If the right child already had a red left child (rl), the
 * merged node holds four keys: l, i, rl, r. That is a 5-node, one key
 * too many, so bring rl to the top and split there. rl moves up into
 * the parent's node, i stays below with l, and r is on its own again.
 *
 *       (black) i
 *             /   \
 *      (red) l     r (red)     good to go
 *           / \   / \
 * (black) ll  lr  rl rr (black)
 *        (black) (black)
 *
 *
 *       (black) i                      (red)  rl
 *             /   \                         /   \
 *      (red) l     r (red)    =>   (black) i     r (black)
 *           / \   / \                     / \   / \
 * (black) ll  lr  rl rr (black)   (red) l  rll rlr rr (black)
 *        (black) /\(red)               /\(black)(black)
 *              rll rlr                ll lr
 *          (black) (black)       (black) (black)
 */
void split_5node_left(int *ptr) {
    int i = *ptr;
    int r = nodes[i].right;
    int rl = nodes[r].left;
    if (is_red_node(rl)) {
        /*
         * Rotate the 5-node at r to move r to the right
         *
         *         (black) i                     (black) i
         *               /   \                         /   \
         *        (red) l     r (red)    =>     (red) l     rl (red)
         *             / \   / \                     / \   / \
         *   (black) ll  lr  rl rr (black)  (black) ll  lr rll r (red)
         *          (black) /\(red)              (black)(black)/\
         *                rll rlr                            rlr rr
         *            (black) (black)                    (black) (black)
         */
        rotate_right(&nodes[i].right);  /* rl above r */

        /*
         * Rotate the 5-node at i to move i to the left
         *
         *       (black) i                  (black)  rl
         *             /   \                       /   \
         *      (red) l     rl (red)   =>   (red) i     r (red)
         *           / \   / \                   / \   / \
         *         ll  lr rll r                 l rll rlr rr
         *   (black)(black)(black)(red)   (red)(black)(black)(black)
         */
        rotate_left(ptr);               /* rl above i: rl is the new top */

        /*
         * Eject the top of the 5-node, rl. That splits it into a 3-node
         * on the left (l-i) and a 2-node on the right (r).
         *
         *     (black)  rl                     (red)  rl
         *            /   \                         /   \
         *     (red) i     r (red)      => (black) i     r (black)
         *          / \   / \                     / \   / \
         *         l rll rlr rr                  l rll rlr rr
         *   (red)(black)(black)(black)    (red)(black)(black)(black)
         */
        eject_middle(ptr);              /* rl turns red, i and r turn black */
    }
}

/*
 * Make sure that the left child is not a 2-node.
 *
 *               i
 *             /   \
 *      (red) l     r (black)        good to go
 *           / \   / \
 *         ll  lr  rl rr
 *  (black)(black)(black)(black)
 *
 *               i
 *             /   \
 *    (black) l     r (black)        good to go
 *           / \   / \
 *         ll  lr  rl rr
 *    (red)(black)(black)(black)
 *
 * (red or root) i                       (black) i
 *             /   \                           /   \
 *    (black) l     r (black)   =>      (red) l     r (red)
 *           / \   / \                       / \   / \
 *         ll  lr  rl rr                   ll  lr  rl rr
 *  (black)(black)(black)(black)    (black)(black)(black)(black)
 *
 * (red or root) i                     (red)  rl
 *             /   \                        /   \
 *    (black) l     r (black)   =>  (black) i     r (black)
 *           / \   / \                    / \   / \
 *         ll  lr  rl rr                 l rll rlr rr
 *   (black)(black)(red)(black)    (red)(black)(black)(black)
 */
void prepare_left(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    if (is_black_node(l) && !is_red_node(nodes[l].left)) {
        /*
         * The left child is a 2-node: it is black and has no red left child.
         * An empty link below it counts as "not red", so the grandchild test
         * must be !is_red_node, not is_black_node.
         */
        merge_to_children(ptr);
        split_5node_left(ptr);
    }
}

/*
 * Removes the smallest key from the subtree whose top is the node *ptr
 * leads to. Going down, it makes sure the next node on the left has a
 * spare key before stepping into it. Coming back up, fix_up repairs
 * each node on the path. The new top is written back through ptr.
 */
void delete_min_at(int *ptr) {
    int i = *ptr;
    if (i == -1) { return; }          // empty link: there is no node to remove

    int l = nodes[i].left;
    if (l == -1) {
        /*
         * No left child: i holds the smallest key.
         * Because of rule 1 and rule 3, it has no right child either.
         */
        *ptr = nodes[i].right; /* always -1 */
        return;
    }
    /*
     * Make sure the left child has a spare key
     */
    prepare_left(ptr);
    i = *ptr;                     // the top may be new

    delete_min_at(&nodes[i].left);
    fix_up(ptr);
}

/*
 * Removes the smallest key from the tree. The root can change, so pass
 * its address:
 *     delete_min(&root);
 * An empty tree stays empty.
 */
void delete_min(int *ptr) {
    delete_min_at(ptr);
    if (*ptr != -1) {
        nodes[*ptr].is_red = 0; /* rule 4. The top can come back red after
                                   merge and split, or when the root
                                   is split again on the way up. */
    }
}


/*
 * Delete: find the key, then remove it.
 *
 * The rule from delete-min still applies on the way down: before each
 * step, the node we step into must have a spare key.
 *   - Going left: prepare_left, exactly as in delete-min.
 *   - Going right: lean_right first, so that the red link of the node we
 *     are standing in is on the search path, then prepare_right.
 * A key found at the bottom is removed directly. A key found higher up is
 * overwritten with its successor, and the successor is removed from the
 * right subtree instead. That is a step to the right as well, so it gets
 * the same lean_right and prepare_right.
 */

/*
 * Only called right after merge_to_children, so both children exist and
 * are red. If the left child already had a red left child (ll), the
 * merged node holds four keys: ll, l, i, r. That is a 5-node, one key
 * too many, so bring l to the top and split there. l moves up into
 * the parent's node, i stays below with r, and ll is on its own again.
 *
 *       (black) i
 *             /   \
 *      (red) l     r (red)     good to go
 *           / \   / \
 * (black) ll  lr  rl rr (black)
 *        (black) (black)
 *
 *
 *       (black) i                      (red)  l
 *             /   \                         /   \
 *      (red) l     r (red)    =>  (black) ll     i (black)
 *           / \   / \                     / \   / \
 *   (red) ll  lr  rl rr (black) (black) lll llr lr r (red)
 *        /\ (black)(black)           (black)(black)/\
 *     lll llr                                    rl rr
 * (black) (black)                           (black) (black)
 */
void split_5node_right(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int ll = nodes[l].left;
    if (is_red_node(ll)) {
        /*
         * Rotate the 5-node at i to move i to the right
         *
         *         (black) i                     (black) l
         *               /   \                         /   \
         *        (red) l     r (red)    =>    (red) ll     i (red)
         *             / \   / \                     / \   / \
         *     (red) ll  lr  rl rr (black) (black) lll llr lr r (red)
         *          /\ (black)(black)            (black)(black)/\
         *       lll llr                                      rl rr
         *   (black) (black)                             (black) (black)
         */
        rotate_right(ptr);  /* l above i */

        /*
         * Eject the top of the 5-node, l. That splits it into a 2-node
         * on the left (ll) and a 3-node on the right (i-r).
         *
         *        (black) l                         (red) l
         *              /   \                           /   \
         *      (red) ll     i (red)          (black) ll     i (black)
         *            / \   / \         =>            / \   / \
         *  (black) lll llr lr r (red)      (black) lll llr lr r (red)
         *        (black)(black)/\                (black)(black)/\
         *                     rl rr                           rl rr
         *                (black) (black)                 (black) (black)
         */
        eject_middle(ptr);              /* l turns red, ll and i turn black */
    }
}

/*
 * Make sure that the right child is not a 2-node. Call lean_right(ptr)
 * first: then a black right child always has a black left sibling to
 * merge with or borrow from.
 *
 *               i
 *             /   \
 *    (black) l     r (red)        good to go
 *           / \   / \
 *         ll  lr  rl rr
 *  (black)(black)(black)(black)
 *
 *               i
 *             /   \
 *    (black) l     r (black)        good to go
 *           / \   / \
 *         ll  lr  rl rr
 *  (black)(black)(red)(black)
 *
 * (red or root) i                       (black) i
 *             /   \                           /   \
 *    (black) l     r (black)   =>      (red) l     r (red)
 *           / \   / \                       / \   / \
 *         ll  lr  rl rr                   ll  lr  rl rr
 *  (black)(black)(black)(black)    (black)(black)(black)(black)
 *
 * (red or root) i                     (red)  l
 *             /   \                        /   \
 *    (black) l     r (black)   => (black) ll    i (black)
 *           / \   / \                    / \   / \
 *         ll  lr  rl rr               lll llr lr r
 *   (red)(black)(black)(black) (black)(black)(black)(red)
 */
void prepare_right(int *ptr) {
    int i = *ptr;
    int r = nodes[i].right;
    if (is_black_node(r) && !is_red_node(nodes[r].left)) {
        /*
         * The right child is a 2-node: it is black and has no red left child.
         * An empty link below it counts as "not red", so the grandchild test
         * must be !is_red_node, not is_black_node.
         */
        merge_to_children(ptr);
        split_5node_right(ptr);
    }
}


/*
 * Lean right: when the 3-node (l-i) is leaning left, rotate it to lean
 * right. delete_at does this before each step to the right, so that the
 * red link of the node we are standing in is on the search path.
 *
 *                    i
 *                   / \      good to go
 *  (black or none) l   r
 *
 *          i
 *         / \                good to go
 *  (red) l   r (red)
 *
 *         i (some color)                  l (same color)
 *        / \                             / \
 * (red) l   r (black)      =>          ll   i (red)
 *      / \                                 / \
 *    ll  lr                               lr  r (black)
 *
 * Same two keys in the same 2-3 node, now leaning right. l takes i's
 * color, so the node above sees no change.
 */
void lean_right(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;
    if (is_red_node(l) && !is_red_node(r)) {
        rotate_right(ptr);       /* *ptr changes only when we rotate */
    }
}

/*
 * Removes val from the subtree whose top is the node *ptr leads to, if
 * it is there. Going down, it makes sure the next node on the path has a
 * spare key before stepping into it. Coming back up, fix_up repairs each
 * node on the path. The new top is written back through ptr.
 */
void delete_at(int *ptr, int val) {
    int i = *ptr;
    if (i == -1) { return; }          // empty link: there is no node to remove

    if (val < nodes[i].data) {
        prepare_left(ptr);
        i = *ptr;                     // the top may be new
        delete_at(&nodes[i].left, val);
    } else if (val > nodes[i].data) {
        lean_right(ptr);              // lean right since moving towards right
        prepare_right(ptr);
        i = *ptr;                     // the top may be new
        delete_at(&nodes[i].right, val);
    } else {
        int l = nodes[i].left;
        int r = nodes[i].right;

        /*
         * If i is a leaf, just remove it. It is red, or the last key in
         * the tree, so rule 3 still holds.
         *
         *     i
         *    / \
         *  -1   -1
         */
        if (l == -1 && r == -1) {
            *ptr = -1;
            return;
        }

        /*
         * If i is the top of a 3-node leaf, rotate first, so that l stays
         * and i is the red node that goes.
         *
         *      (black) i            (black) l
         *             / \                  / \
         *      (red) l   -1    =>        -1   i (red)
         *           / \                      / \
         *         -1  -1                   -1  -1
         */
        if (is_red_node(l) && r == -1) {
            rotate_right(ptr);
            nodes[l].right = -1;    // *ptr == l
            return;
        }

        /*
         * Otherwise i has a right subtree. We will overwrite i's key with
         * its successor and remove the successor instead. The successor is
         * in the right subtree, so prepare a step to the right first.
         */

        lean_right(ptr);
        prepare_right(ptr);

        /* If that moved i down to the right, find it again there. */
        if (i != *ptr) {
            /* assert l == *ptr */
            delete_at(&nodes[l].right, val);
        } else {
            /*
             * i is still the top: overwrite its key with the successor's
             * and remove the successor from the right subtree.
             */
            int min = r;
            while (nodes[min].left != -1) {
                min = nodes[min].left;
            }
            nodes[i].data = nodes[min].data;
            delete_min_at(&nodes[i].right);
        }
    }
    fix_up(ptr);
}

/*
 * Removes val from the tree, if it is there. The root can change, so
 * pass its address:
 *     delete(&root, val);
 */
void delete(int *root_ptr, int val) {
    delete_at(root_ptr, val);
    if (*root_ptr != -1) {
        nodes[*root_ptr].is_red = 0; /* rule 4. The top can come back red after
                                        merge and split, or when the root
                                        is split again on the way up. */
    }
}