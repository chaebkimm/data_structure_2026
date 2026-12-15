# 이진 탐색 트리

* 다음 코드를 설명해보세요.

  ```c
  enum { CAP = 12 };

  int arr[CAP] = {1, 3, 5, 7, 9, 11};
  int front = 0, rear = 5;

  int linear_search(int target) {
      for (int i = front; i <= rear; i++) {
          if (arr[i] == target) { return i; }
      }
      return -1;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int binary_search(int target) {
      int low = front;
      int high = rear;
      while (low <= high) {
          int mid = (low + high) / 2;
          if (target == arr[mid]) {
              return mid;
          } else if (target < arr[mid]) {
              high = mid - 1;
          } else {
              low = mid + 1;
          }
      }
      return -1;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  struct Tree_Node {
      int data;
      int left;
      int right;
  };

  struct Tree_Node nodes[CAP];
  int nodes_size = 0;

  int new_node(int val, int l, int r) {
      if (nodes_size == CAP) { return -1; }
      int i = nodes_size++;
      nodes[i].data = val;
      nodes[i].left = l;
      nodes[i].right = r;
      return i;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int convert_bst(int low, int high) {
      if (low > high) { return -1; }
      int mid = (low + high) / 2;
      int l = convert_bst(low, mid - 1);
      int r = convert_bst(mid + 1, high);
      return new_node(arr[mid], l, r);
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int *bst_search(int *root, int val) {
      int *ptr = root;
      while (*ptr != -1
             && val != nodes[*ptr].data) {
          if (val < nodes[*ptr].data) {
              ptr = &nodes[*ptr].left;
          } else {
              ptr = &nodes[*ptr].right;
          }
      }
      return ptr;
  }

  void bst_add(int *root, int val) {
      int *ptr = bst_search(root, val);
      if (*ptr != -1) { return; }
      *ptr = new_node(val, -1, -1);
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void bst_delete(int *ptr) {
      if (*ptr == -1) { return; }
      if (nodes[*ptr].left == -1) {
          *ptr = nodes[*ptr].right;
          return;
      }
      if (nodes[*ptr].right == -1) {
          *ptr = nodes[*ptr].left;
          return;
      }
      int *next = &nodes[*ptr].right;
      while (nodes[*next].left != -1) {
          next = &nodes[*next].left;
      }
      nodes[*ptr].data = nodes[*next].data;
      bst_delete(next);
  }
  ```
