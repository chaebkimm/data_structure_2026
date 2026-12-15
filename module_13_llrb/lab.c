/*
 * Left-Leaning Red-Black Tree (LLRB)
 *
 * This tree is a binary-tree implementation of 2-3 tree, which is used
 * to balance search trees. A 2-3 tree is a conceptual tree which is always
 * perfectly balanced by changing the height only through the root. Each
 * 2-3 node is composed of a single red-black tree node (2-node) or two
 * red-black tree nodes (3-node). Red color means the node is in same
 * 2-3 node with its parent.
 *
 * Rules that hold after every add_val() and delete_min():
 *   1. A red node is always a left child (the tree "leans left").
 *   2. A red node never has a red child.
 *   3. Every path from the root down to an empty link passes the same
 *      number of black nodes.
 *   4. The root is black.
 */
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

/* Check if i is a red node */
int is_red(int i)
    { return i != -1 && nodes[i].red; }

/* Check if l is a red node, assume ptr is valid */
int red_l(int *ptr)
    { return is_red(nodes[*ptr].left); }

/* Check if r is a red node, assume ptr is valid */
int red_r(int *ptr)
    { return is_red(nodes[*ptr].right); }

/* Check if ll is a red node, assume ptr is valid and has left child */
int red_ll(int *ptr)
    { return red_l(&nodes[*ptr].left); }

/* Check if rl is a red node, assume ptr is valid and has right child */
int red_rl(int *ptr)
    { return red_l(&nodes[*ptr].right); }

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
    int rl = nodes[r].left;
    nodes[r].left = i;
    nodes[i].right = rl;
    nodes[r].red = nodes[i].red;
    nodes[i].red = 1;
    *ptr = r;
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
    int lr = nodes[l].right;
    nodes[l].right = i;
    nodes[i].left = lr;
    nodes[l].red = nodes[i].red;
    nodes[i].red = 1;
    *ptr = l;
}

/*
 * Eject middle: both children are red. That is three keys in one
 * node, more than a 2-3 node may hold, so split it. The children
 * turn black (two separate nodes) and i turns red (the middle key
 * moves up into the parent's node). No link changes, and the number
 * of black nodes on every path stays the same. 
 *
 *              i (black)                  i (red)
 *             / \                        / \
 *      (red) l   r (red)   =>   (black) l   r (black)
 *           / \ / \                    / \ / \ 
 *         ll lr rl rr                ll lr rl rr
 * 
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
    if (red_r(ptr) && !red_l(ptr)) {
        rotate_left(ptr);
    }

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
    if (red_l(ptr) && red_ll(ptr)) {
        rotate_right(ptr);
    }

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
    if (red_l(ptr) && red_r(ptr)) {
        eject_middle(ptr);
    }
}

/* Add a value to the llrb subtree */
void add_at(int *ptr, int val) {
    int i = *ptr;

    /* If the current node is empty, save a new node to the address */
    if (i == -1) {
        *ptr = new_node(val);
        return;
    }

    if (val == nodes[i].data) {
        /* Not add duplicate value */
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

/* Add a value to the llrb tree */
void add_val(int *root, int val) {
    /* Add a value with recursion */
    add_at(root, val);

    /* New node might fail on an empty tree, so root could still be -1 */
    if (*root == -1) { return; }

    /* Root could become red during fix */
    nodes[*root].red = 0;
}

/* Check if i is a black node */
int is_black(int i)
    { return i != -1 && !nodes[i].red; }

/* Check if l is a black node, assume ptr is valid */
int black_l(int *ptr)
    { return is_black(nodes[*ptr].left); }

/*
 * Merge: i's key comes down and joins both children in one node.
 * Only called from delete_min_at, when the left child is black. A black
 * left child forces a black right sibling (rules 1 and 3), so both
 * children exist and are black.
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
    nodes[i].red = 0;
    nodes[l].red = 1;
    nodes[r].red = 1;
}

/* Delete the minimum value from the llrb subtree.
 * Trust caller will not try to delete from an empty tree
 */
void delete_min_at(int *ptr) {

    /* If this 2-3 node has no left child 2-3 node, it does not have
     * a right child 2-3 node either. It is a leaf 2-3 node. Since llrb is
     * left-leaning, the right child cannot be the same 2-3 node.
     * Hence, right child is always -1 and this is leaf llrb node.
     */
    if (nodes[*ptr].left == -1) {
        *ptr = -1;
        return;
    }

    /* We always make l to be 3-node or more so we can delete it without
     * losing balance. When l is a 2-node, i is always a 3-node or more
     * unless i is the root. Take i and merge it with l
     */

    /* Check if l is a 2-node */
    if (black_l(ptr) && !red_ll(ptr)) {
        /* Merge i to l*/
        merge_to_children(ptr);

        /* If r was 3-node, it is 5-node now. It cannot be fixed on the way
         * back up, so bring rl to the top and split there. rl moves up into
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
        if (red_rl(ptr)) {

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
            rotate_right(&nodes[*ptr].right);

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
            rotate_left(ptr);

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
            eject_middle(ptr);
        }
    }

    /* Recursion at left child */
    delete_min_at(&nodes[*ptr].left);

    /* Fix invariant */
    fix_up(ptr);
}

/* Delete the minimum value from the llrb tree */
void delete_min(int *root) {
    /* Reject empty tree */
    if (*root == -1) { return; }

    /* Delete the minimum value */
    delete_min_at(root);

    /* Root might be deleted */
    if (*root == -1) { return; }

    /* Root could become red during fix */
    nodes[*root].red = 0;
}
