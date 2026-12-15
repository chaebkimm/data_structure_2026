# 데이터를 연결하는 코드

* 다음 코드를 설명해보세요.

  ```c
  struct Linked_Node {
    int data;
    int next;
  };
  enum { CAPACITY = 10 };
  struct Linked_Node lnodes[CAPACITY];
  ```

* 다음 코드를 설명해보세요.

  ```c
  void link_lnode(int prev, int node) {
    lnodes[node].next = lnodes[prev].next;
    lnodes[prev].next = node;
  }

  int delete_next_lnode(int prev) {
    int node = lnodes[prev].next;
    if (node != -1) {
      lnodes[prev].next = lnodes[node].next;
      lnodes[node].next = -1;
    }
    return node;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int free_head = -1;

  void init_lnodes_pool(void) {
    static int initialized = 0;
    if (initialized) { return; }
    initialized = 1;
    for (int i = 0; i < CAPACITY - 1; i++) {
      lnodes[i].next = i + 1;
    }
    lnodes[CAPACITY - 1].next = -1;
    free_head = 0;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int new_lnode(void) {
    init_lnodes_pool();
    if (free_head == -1) {
      return -1;
    }
    int node = free_head;
    free_head = lnodes[free_head].next;
    lnodes[node].next = -1;
    return node;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void free_lnode(int node) {
    if (node == -1) {
      return;
    }
    lnodes[node].next = free_head;
    free_head = node;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int qhead = -1;
  int qtail = -1;
  int is_empty(void) { return qhead == -1; }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void enqueue_lnode(int node) {
    if (node == -1) {
      return;
    }
    if (is_empty()) {
      qhead = qtail = node;
    } else {
      lnodes[qtail].next = node;
      qtail = node;
    }
    lnodes[qtail].next = -1;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int dequeue_lnode(void) {
    if (is_empty()) {
      return -1;
    }
    int oldest = qhead;
    qhead = lnodes[qhead].next;
    if (qhead == -1) {
      qtail = -1;
    }
    lnodes[oldest].next = -1;
    return oldest;
  }
  ```
