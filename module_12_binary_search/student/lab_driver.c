#include <assert.h>
#include <stdio.h>

#include "lab.c"

static void show_lookup(int root, int key) {
    printf("Key %d: linear array index %d, binary array index %d, BST node index %d\n",
           key, linear_search(key), binary_search(key), bst_search(root, key));
}

int main(void) {
    printf("Active array:");
    for (int i = front; i <= rear; ++i) {
        printf(" %d", arr[i]);
    }
    putchar('\n');

    int root = convert_bst(front, rear);
    assert(root == 5 && nodes_size == 6);
    printf("Root: key %d at node %d\n", nodes[root].data, root);
    show_lookup(root, 7);
    show_lookup(root, 8);

    int parent = bst_search(root, 7);
    assert(parent == 2 && nodes[parent].right == -1);
    int added = bst_add(root, 8);
    assert(added == 6 && nodes[parent].right == added && nodes_size == 7);
    printf("Insert 8: right child of %d is node %d (%d nodes used)\n",
           nodes[parent].data, added, nodes_size);
    show_lookup(root, 8);

    int duplicate = bst_add(root, 8);
    assert(duplicate == added && nodes_size == 7);
    printf("Insert 8 again: node %d (%d nodes used)\n", duplicate, nodes_size);
    return 0;
}
