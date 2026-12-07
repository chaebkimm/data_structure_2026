#include <assert.h>
#include <stdio.h>

#include "lab.c"

static void show_lookup(int *root, int key) {
    printf("Key %d: linear array index %d, binary array index %d, BST node index %d\n",
           key, linear_search(key), binary_search(key), *bst_search(root, key));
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
    show_lookup(&root, 7);
    show_lookup(&root, 8);

    int *left_of_nine = bst_search(&root, 7);
    int *link_for_eight = bst_search(&root, 8);
    assert(left_of_nine == &nodes[4].left && *left_of_nine == 2);
    assert(link_for_eight == &nodes[2].right && *link_for_eight == -1);
    printf("Find 8: nodes[%d].right holds %d\n", *left_of_nine, *link_for_eight);

    bst_add(&root, 8);
    assert(*link_for_eight == 6 && nodes_size == 7);
    printf("Insert 8: nodes[%d].right now holds %d (%d slots allocated)\n",
           *left_of_nine, *link_for_eight, nodes_size);
    show_lookup(&root, 8);

    bst_add(&root, 8);
    assert(*link_for_eight == 6 && nodes_size == 7);
    printf("Insert 8 again: node %d (%d slots allocated)\n", *link_for_eight, nodes_size);

    bst_delete(&root);
    assert(root == 5 && nodes[root].data == 7);
    assert(*left_of_nine == 6 && bst_search(&root, 8) == left_of_nine);
    assert(*bst_search(&root, 5) == -1 && nodes_size == 7);
    printf("Delete root key 5: node %d now holds %d (%d slots allocated)\n",
           root, nodes[root].data, nodes_size);
    printf("nodes[%d].left now leads to key %d at node %d\n",
           nodes[root].right, nodes[*left_of_nine].data, *left_of_nine);
    show_lookup(&root, 5);
    return 0;
}
