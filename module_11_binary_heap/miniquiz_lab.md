# 힙

* 다음 코드를 설명해보세요.

  ```c
  enum { CAPACITY = 5 };
  int pq[CAPACITY];
  int size;

  void init_pqueue(void) { size = 0; }
  int comp(int x, int y) { return x < y; }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int parent(int i) { return (i - 1) / 2; }

  int sift_up(int i, int data) {
      int p = parent(i);
      while (i > 0 && comp(data, pq[p])) {
          pq[i] = pq[p];
          i = p;
          p = parent(i);
      }
      return i;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int left(int i) { return i * 2 + 1; }
  int right(int i) { return i * 2 + 2; }

  int priority_child(int i) {
      int l = left(i);
      int r = right(i);
      int child = -1;
      if (r < size && comp(pq[r], pq[l])) {
          child = r;
      } else if (l < size) {
          child = l;
      }
      return child;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int sift_down(int i, int data) {
      int c = priority_child(i);
      while (c != -1 && comp(pq[c], data)) {
          pq[i] = pq[c];
          i = c;
          c = priority_child(i);
      }
      return i;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void enqueue(int data) {
      int pos = sift_up(size, data);
      pq[pos] = data;
      size++;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int dequeue(void) {
      int root = pq[0];
      int data = pq[--size];
      int pos = sift_down(0, data);
      pq[pos] = data;
      return root;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void heapify(void) {
      for (int i = parent(size - 1); i >= 0;
           i--) {
          int data = pq[i];
          int pos = sift_down(i, data);
          pq[pos] = data;
      }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  void heap_sort(int sorted[]) {
      int old_size = size;
      for (int i = 0; i < old_size; i++) {
          sorted[i] = dequeue();
      }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int main(void) {
      pq[0] = 9;
      pq[1] = 6;
      pq[2] = 5;
      size = 3;
      heapify();
      enqueue(3);
      enqueue(1);
      int sorted[CAPACITY];
      heap_sort(sorted);
      return 0;
  }
  ```
