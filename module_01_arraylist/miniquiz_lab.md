# 배열에 데이터를 저장하는 코드

* 다음 코드를 설명해보세요.

  ```c
  int array[10] = {100, 200, 300, 400, 500, 0, 0, 0, 0, 0};
  int capacity = 10;
  int size = 5;
  ```

* 다음 코드를 설명해보세요.

  ```c
  int pos = 1;
  if (pos >= 0 && pos < size) {
      int data = array[pos];
      array[pos] = 500;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int target = 300;
  int i;
  for (i = 0; i < size; i += 1) {
      if (array[i] == target) {
              break;
      }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  if (pos >= 0 && pos < size) {
      for (i = pos + 1; i < size;
           i += 1){
          array[i - 1] = array[i];
      }
      size = size - 1;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  if (pos >= 0 && pos <= size && size < capacity) {
      for (i = size - 1; i >= pos;
           i -= 1) {
          array[i + 1] = array[i];
      }
      array[pos] = 600;
      size = size + 1;
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  char eq[10] = "1+2-3";
  int eq_capacity = 10;
  int eq_size = 5;
  ```

* 다음 코드를 설명해보세요.

  ```c
  i = 0;
  int result = eq[i++] - '0';
  while (i < size) {
      int op = eq[i++];
      int num = eq[i++] - '0';
      if (op == '+') {
          result += num;
      } else if (op == '-') {
          result -= num;
      } else {
          break;
      }
  }
  ```

* 리스트를 동적 배열로 구현하는 방법을 설명해보세요.

* 배열을 바꾸는 작업의 누적 효율을 계산해보세요.
