#include <assert.h>
#include <stdio.h>

#include "lab.c"

int main(void) {
    /* The supplied array stores key 5 at arr[2]. */
    assert(linear_search(5) == 2);
    assert(binary_search(5) == 2);
    assert(linear_search(8) == -1);
    assert(binary_search(8) == -1);

    /* Both subtrees are built before the root, so key 5 lives at nodes[5]. */
    int root = convert_bst(front, rear);
    assert(root == 5 && nodes_size == 6);
    assert(nodes[root].data == 5);
    assert(bst_search(root, 5) == root);
    assert(bst_search(root, 8) == -1);

    /* Searching for 8 visits 5, 9, then 7. Its insertion fills 7's right link. */
    int parent = bst_search(root, 7);
    assert(parent >= 0 && parent < nodes_size);
    assert(nodes[parent].right == -1);
    int added = bst_add(root, 8);
    assert(added == 6 && nodes_size == 7);
    assert(nodes[parent].right == added && nodes[added].data == 8);
    assert(bst_search(root, 8) == added);
    assert(binary_search(8) == -1);

    int duplicate = bst_add(root, 8);
    assert(duplicate == added && nodes_size == 7);

    /* Add your own cases from the lab guide here. */
    puts("Module 12 student BST checks passed.");
    return 0;
}
