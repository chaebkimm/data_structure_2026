#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include "lab.c"

static void check_sample_tree(void) {
    /* Children occupy pool slots before their parent. */
    const struct Tree_Node expected[] = {
        {3, -1, -1}, {1, -1, 0}, {7, -1, -1},
        {11, -1, -1}, {9, 2, 3}, {5, 1, 4}
    };

    assert(front == 0 && rear == 5 && nodes_size == 0);
    int root = convert_bst(front, rear);
    assert(root == 5 && nodes_size == 6);
    for (int i = 0; i < nodes_size; ++i) {
        assert(nodes[i].data == expected[i].data);
        assert(nodes[i].left == expected[i].left);
        assert(nodes[i].right == expected[i].right);
        assert(bst_search(root, expected[i].data) == i);
    }
    assert(binary_search(5) == 2 && bst_search(root, 5) == 5);
    assert(bst_search(nodes[root].left, 9) == -1);

    int added = bst_add(root, 8);
    assert(added == 6 && nodes[2].right == added);
    assert(bst_search(root, 8) == added && binary_search(8) == -1);

    /* A second tree can use the five remaining slots without replacing the first. */
    int other_root = convert_bst(1, 5);
    assert(other_root == CAP - 1 && nodes_size == CAP);
    assert(bst_search(other_root, 1) == -1 && bst_search(root, 1) == 1);
    assert(bst_search(other_root, 8) == -1 && bst_search(root, 8) == added);
}

static void check_sorted_ranges(void) {
    for (int i = 0; i < CAP; ++i) {
        arr[i] = 2 * i - CAP;
    }

    /* Try every inclusive subrange, including empty and full-capacity ranges. */
    for (int low = 0; low < CAP; ++low) {
        for (int high = low - 1; high < CAP; ++high) {
            front = low;
            rear = high;
            nodes_size = 0;
            int root = convert_bst(low, high);
            int count = high - low + 1;
            assert(nodes_size == count && root == count - 1);

            for (int i = 0; i < CAP; ++i) {
                int key = 2 * i - CAP;
                int expected = (low <= i && i <= high) ? i : -1;
                assert(linear_search(key) == expected);
                assert(binary_search(key) == expected);
                int found = bst_search(root, key);
                if (expected == -1) {
                    assert(found == -1);
                } else {
                    assert(found >= 0 && found < count && nodes[found].data == key);
                }
                assert(linear_search(key + 1) == -1);
                assert(binary_search(key + 1) == -1);
                assert(bst_search(root, key + 1) == -1);
            }
        }
    }
}

static void check_unsorted_linear_search(void) {
    front = 0;
    rear = 2;
    arr[0] = INT_MAX;
    arr[1] = INT_MIN;
    arr[2] = -1;
    assert(linear_search(INT_MIN) == 1);
    assert(linear_search(-1) == 2);
    assert(linear_search(0) == -1);
}

static void check_pool_and_insertion(void) {
    nodes_size = 0;
    int left = new_node(INT_MIN, -1, -1);
    int right = new_node(INT_MAX, -1, -1);
    int root = new_node(0, left, right);
    assert(left == 0 && right == 1 && root == 2);
    assert(bst_search(root, INT_MIN) == left);
    assert(bst_search(root, INT_MAX) == right);
    assert(bst_add(root, INT_MAX) == right && nodes_size == 3);

    int parent = left;
    for (int i = 3; i < CAP; ++i) {
        int added = bst_add(root, INT_MIN + i);
        assert(added == i && nodes_size == i + 1);
        assert(nodes[parent].right == added);
        assert(nodes[added].left == -1 && nodes[added].right == -1);
        parent = added;
    }

    assert(bst_add(root, INT_MIN + 1) == -1);
    assert(new_node(1, -1, -1) == -1);
    assert(nodes_size == CAP && nodes[3].left == -1);
    assert(bst_add(root, INT_MIN) == left && nodes_size == CAP);
    for (int i = 0; i < CAP; ++i) {
        assert(bst_search(root, nodes[i].data) == i);
    }

    nodes_size = 0;
    root = bst_add(-1, 9);
    assert(root == 0 && nodes_size == 1);
    int child = bst_add(root, 5);
    assert(child == 1 && nodes[root].left == child);
    assert(bst_search(root, 9) == root && bst_search(root, 5) == child);
}

int main(void) {
    check_sample_tree();
    check_sorted_ranges();
    check_unsorted_linear_search();
    check_pool_and_insertion();
    puts("PASS: core array search, BST construction, lookup, insertion, and pool checks");
    return 0;
}
