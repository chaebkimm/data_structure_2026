# 트리를 깊이 탐색하는 코드

* 다음 코드를 설명해보세요.

  ```c
  void tree_traversal(int i) {
      if (i < 0) { return; }
      /* preorder */
      tree_traversal(nodes[i].left);
      /* inorder */
      tree_traversal(nodes[i].right);
      /* postorder */
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int progress[10] = {0};

  void tree_traversal_proceed(int i) {
      if (i < 0) {
          pop();
          return;
      }
      int step = progress[i]++;
      switch (step) {
          case 0: /* preorder */
              push(nodes[i].left);
              return;
          case 1: /* inorder */
              push(nodes[i].right);
              return;
          case 2: /* postorder */
              pop();
              return;
      }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void tree_traversal_with_stack(int root_index) {
      top = -1;
      push(root_index);
      while (!is_empty()) {
          tree_traversal_proceed(peek());
      }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int build_tree_from_postfix() {
      top = -1;
      nodes_size = 0;
      for (int i = 0; postfix[i] != '\0';
           i++) {
          char c = postfix[i];
          nodes[i].data = c;
          if (c >= '0' && c <= '9') {
              nodes[i].left = -1;
              nodes[i].right = -1;
          } else {
              nodes[i].right = pop();
              nodes[i].left = pop();
          }
          push(i);
          nodes_size++;
      }
      return pop();
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  char infix[20] = "";
  int infix_pos = 0;

  int prec2(char c) {
      if (c >= '0' && c <= '9') { return 3; }
      else { return prec(c); }
  }

  void write_char(char c) {
      infix[infix_pos++] = c;
  }
  ```

* 수식 트리를 괄호가 있는 infix 형식으로 적는 _write_infix를 만들기 위해 어떻게 tree_traversal을 수정하면 될지 설명해보세요.

* 다음 코드를 설명해보세요.

  ```c
  void write_infix(int root) {
      infix_pos = 0;
      _write_infix(root);
      write_char('\0');
  }
  ```
