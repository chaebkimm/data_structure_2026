/*
 * Left-Leaning Red-Black Tree (LLRB)
 * 
 * This tree is an binary-tree implementation of 2-3 tree to balance search trees. 
 * 2-3 tree is a conceptual tree which 
 */
enum { CAP = 100 };

struct Rbtree_Node {
    int data;
    int left;
    int right;
    int red;
};

struct Rbtree_Node nodes[CAP];
int size = 0;

int new_node(int val) {
    if (size == CAP) { return -1; }
    int i = size++;
    nodes[i].data = val;
    nodes[i].left = -1;
    nodes[i].right = -1;
    nodes[i].red = 1;
    return i;
}

int is_red(int i) 
    { return i != -1 && nodes[i].red; }

int red_l(int *ptr) 
    { return is_red(nodes[*ptr].left); }

int red_r(int *ptr) 
    { return is_red(nodes[*ptr].right); }

int red_ll(int *ptr) 
    { return red_l(&nodes[*ptr].left); }

int red_rl(int *ptr) 
    { return red_l(&nodes[*ptr].right); }
    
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

void eject_middle(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;
    nodes[i].red = 1;
    nodes[l].red = 0;
    nodes[r].red = 0;
}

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

void add_at(int *ptr, int val) {
    int i = *ptr;
    if (i == -1) {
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
    if (*root != -1) {
        nodes[*root].red = 0;
    }
}

int is_black(int i) {
    return i != -1 && !nodes[i].red;
}

int black_l(int *ptr) 
    { return is_black(nodes[*ptr].left); }

int black_r(int *ptr) 
    { return is_black(nodes[*ptr].right); }

void merge_to_children(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;
    nodes[i].red = 0;
    nodes[l].red = 1;
    nodes[r].red = 1;
}

void prepare_left(int *ptr) {
    if (black_l(ptr) && !red_ll(ptr)) {
        merge_to_children(ptr);
        if (red_rl(ptr)) {
            rotate_right(&nodes[*ptr].right);
            rotate_left(ptr);
            eject_middle(ptr);
        }
    }
}

void delete_min_at(int *ptr) {
    if (*ptr == -1) { return; }

    if (nodes[*ptr].left == -1) {
        *ptr = -1;
        return;
    }

    prepare_left(ptr);
    delete_min_at(&nodes[*ptr].left);

    fix_up(ptr);
}

void delete_min(int *root) {
    delete_min_at(root);
    if (*root != -1) {
        nodes[*root].red = 0;
    }
}

void lean_right(int *ptr) {
    if (red_l(ptr)) {
        rotate_right(ptr);
    }
}

void prepare_right(int *ptr) {
    if (black_r(ptr) && !red_rl(ptr)) {
        merge_to_children(ptr);
        if (red_ll(ptr)) {
            rotate_right(ptr);
            eject_middle(ptr);
        }
    }
}

void delete_at(int *ptr, int val) {
    int i = *ptr;
    if (i == -1) { return; }

    if (val < nodes[i].data) {
        prepare_left(ptr);
        delete_at(&nodes[*ptr].left, val);
    } else if (val > nodes[i].data) {
        lean_right(ptr);
        prepare_right(ptr);
        delete_at(&nodes[*ptr].right, val);
    } else {
        if (nodes[i].right == -1) {
            if (red_l(ptr)) {
                rotate_right(ptr);
                nodes[*ptr].right = -1;
            } else {
                *ptr = -1;
            }
            return;
        }

        lean_right(ptr);
        prepare_right(ptr);

        if (i != *ptr) {
            delete_at(&nodes[*ptr].right, val);
        } else {
            int min = nodes[i].right;
            while (nodes[min].left != -1) {
                min = nodes[min].left;
            }
            nodes[i].data = nodes[min].data;
            delete_min_at(&nodes[i].right);
        }
    }
    fix_up(ptr);
}

void delete_val(int *root, int val) {
    delete_at(root, val);
    if (*root != -1) {
        nodes[*root].red = 0;
    }
}