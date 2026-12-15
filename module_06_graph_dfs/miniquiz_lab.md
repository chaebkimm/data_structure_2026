# 그래프를 깊이 탐색하는 코드

* 다음 코드를 설명해보세요.

  ```c
  void _edge_iteration_(int node) {
    visit_num[node] = ++visit_time;
    for (int i = 0; i < nodes[node].adj_size;
         i++) {
      int adj = nodes[node].adj_list[i];
      if (visit_num[adj] == 0) {
        parent[adj] = node;
        _edge_iteration_(adj);
      } else if (adj == parent[node]) {
      } else if (visit_num[adj]
               < visit_num[node]) {
      } else if (visit_num[adj]
               > visit_num[node]) {
      } else {
      }
    }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void init_visit() {
    visit_time = 0;
    for (int i = 0; i < nodes_size; i++) {
      visit_num[i] = 0;
      parent[i] = -1;
    }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  struct GraphEdge {
    int from, to;
  };
  struct GraphEdge edges[45];
  int edges_size = 0;
  ```

* 다음 코드를 설명해보세요.

  ```c
  int edge_index[10][10] = {0};

  void add_edge(int u, int v) {
    int index = edges_size++;
    edges[index].from = u;
    edges[index].to = v;
    edge_index[u][v] = index;
    edge_index[v][u] = index;
  }
  ```

* 리스트에 간선을 추가하는 _init_edges_list 를 만들기 위해 어떻게 _edge_iteration_을 수정하면 될지 설명해보세요.

* 다음 코드를 설명해보세요.

  ```c
  void init_edges_list(int start_node) {
    init_visit();
    edges_size = 0;
    for (int i = 0; i < nodes_size; i++) {
      for (int j = 0; j < nodes_size; j++) {
        edge_index[i][j] = -1;
      }
    }
    _init_edges_list(start_node);
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int bcc[9][45];
  int bcc_size[9] = {0};
  int current_bcc = 0;

  void close_bcc(int start_edge) {
      int cur = current_bcc++;
      int pos = 0;
      int edge;
      do {
          edge = pop();
          bcc[cur][pos++] = edge;
      } while (edge != start_edge);
      bcc_size[cur] = pos;
  }
  ```

* 끈끈한 간선을 저장하는 _find_bcc를 만들기 위해 어떻게 _edge_iteration_을 수정하면 될지 설명해보세요.

* 다음 코드를 설명해보세요.

  ```c
  void find_bcc(int start_node) {
      init_visit();
      save_back_num(start_node);
      top = -1;
      init_visit();
      _find_bcc(start_node);
  }
  ```
