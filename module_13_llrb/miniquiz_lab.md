# 왼쪽으로 기울어진 레드 블랙 트리

* 다음 코드를 설명해보세요.

  ```c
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
  ```

* 다음 코드를 설명해보세요.

  ```c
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
  ```

* 다음 코드를 설명해보세요.

  ```c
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

  void add_val(int *root, int val) {
      add_at(root, val);
      if (*root == -1) { return; }
      nodes[*root].red = 0;
  }
  ```
