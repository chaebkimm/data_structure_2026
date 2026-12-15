# 큐와 BFS 코드

* 다음 코드를 설명해보세요.

  ```c
  enum { N = 5 };
  int maze[N][N] = {
    {0, 0, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 1, 1, 1, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
  };
  struct point {
    int y, x;
  };
  int is_wall(struct point p) {
    return maze[p.y][p.x] == 0;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  struct point cur_point;
  int state;
  void init_iter(struct point p) {
    cur_point = p;
    state = 0;
  }
  int has_next_iter(void) {
    return state < 4;
  }

  struct point next_iter(void) {
    struct point p = cur_point;
    switch (state) {
      case 0: p.x += 1; break;
      case 1: p.x -= 1; break;
      case 2: p.y += 1; break;
      case 3: p.y -= 1; break;
    }
    ++state;
    return p;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  struct point queue[N * N];
  int front, rear;
  void enqueue(struct point data) {
    queue[++rear] = data;
  }
  struct point dequeue(void) {
    return queue[front++];
  }
  int is_empty_queue(void) {
    return front > rear;
  }
  void init_queue(void) {
    front = 0; rear = -1;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int dist[N][N];
  void set_dist(struct point p, int d) {
    dist[p.y][p.x] = d;
  }
  int get_dist(struct point p) {
    return dist[p.y][p.x];
  }

  enum { INF = N * N };
  void init_bfs(struct point s) {
    init_queue();
    struct point p;
    for (p.y = 0; p.y < N; p.y++) {
      for (p.x = 0; p.x < N; p.x++) {
        set_dist(p, INF);
      }
    }
    if (!is_wall(s)) {
      set_dist(s, 0);
      enqueue(s);
    }
  }

  void bfs(struct point start) {
    init_bfs(start);
    while (!is_empty_queue()) {
      struct point c = dequeue();
      init_iter(c);
      while (has_next_iter()) {
        struct point p = next_iter();
        if (is_wall(p)
            || get_dist(p) != INF) {
          continue;
        }
        set_dist(p, get_dist(c) + 1);
        enqueue(p);
      }
    }
  }
  ```
