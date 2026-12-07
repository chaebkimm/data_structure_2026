#include <assert.h>
#include <stdio.h>

#include "lab.c"

int main(void) {
    /* The supplied array stores 7 at arr[3]. */
    assert(linear_search(7) == 3);
    assert(binary_search(7) == 3);
    assert(linear_search(8) == -1);
    assert(binary_search(8) == -1);

    /* Both subtrees are built before the root, so key 5 lives at nodes[5]. */
    int root = convert_bst(front, rear);
    assert(root == 5 && nodes_size == 6);
    assert(nodes[root].data == 5);
    assert(bst_search(&root, 5) == &root);

    /* The left link of 9 leads to 7. The right link of 7 is empty. */
    int *left_of_nine = bst_search(&root, 7);
    assert(left_of_nine == &nodes[4].left && *left_of_nine == 2);
    assert(nodes[*left_of_nine].data == 7);
    int *right_of_seven = bst_search(&root, 8);
    assert(right_of_seven == &nodes[2].right && *right_of_seven == -1);

    bst_add(&root, 8);
    assert(*right_of_seven == 6 && nodes_size == 7);
    assert(bst_search(&root, 8) == right_of_seven && nodes[6].data == 8);
    assert(binary_search(8) == -1);

    bst_add(&root, 8);
    assert(*right_of_seven == 6 && nodes_size == 7);

    /* The root takes 7's value, and 9's left link now leads directly to 8. */
    bst_delete(&root);
    assert(root == 5 && nodes[root].data == 7);
    assert(bst_search(&root, 7) == &root);
    assert(*left_of_nine == 6 && bst_search(&root, 8) == left_of_nine);
    assert(*bst_search(&root, 5) == -1 && nodes_size == 7);
    assert(linear_search(5) == 2 && binary_search(5) == 2);

    /* Add your own cases from the lab guide here. */
    puts("Module 12 student BST checks passed.");
    return 0;
}
