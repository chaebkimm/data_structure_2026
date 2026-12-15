# 최신 데이터만 꺼내는 코드

* 다음 코드를 설명해보세요.

  ```c
  int stack[10];
  int capacity = 10;
  int top = -1;
  ```

* 다음 코드를 설명해보세요.

  ```c
  void push(int data) {stack[++top] = data;}
  ```

* 다음 코드를 설명해보세요.

  ```c
  int peek() {return stack[top];}
  int pop() {return stack[top--];}
  ```

* 다음 코드를 설명해보세요.

  ```c
  int is_full() {return top + 1 == capacity;}
  int is_empty() {return top == -1;}
  ```

* 다음 코드를 설명해보세요.

  ```c
  int prec(char op) {
      switch (op) {
          case '*': case '/': case '%':
              return 2;
          case '+': case '-':
              return 1;
          default:
              return 0;
      }
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  char eq[8] = "1-2*3+4";
  char postfix[8] = "";

  void convert_to_postfix() {
      int pos = 0;
      top = -1;
      for (int i = 0; eq[i] != '\0'; i++) {
          char c = eq[i];
          if (c >= '0' && c <= '9') {
              postfix[pos++] = c;
          }
          else {
              while (!is_empty()) {
                  char op = peek();
                  if (prec(op) < prec(c)) {
                      break;
                  }
                  postfix[pos++] = pop();
              }
              push(c);
          }
      }
      while (!is_empty()) {
          postfix[pos++] = pop();
      }
      postfix[pos++] = '\0';
  }
  ```

* 다음 코드를 설명해보세요.

  ```c
  int calc(int num1, int num2, int op) {
      switch (op) {
          case '+': return num1 + num2;
          case '-': return num1 - num2;
          case '*': return num1 * num2;
          case '/': return num1 / num2;
          case '%': return num1 % num2;
      }
      return 0;
  }

  int eval_postfix() {
      top = -1;
      for (int i = 0; postfix[i] != '\0';
           i++) {
          char c = postfix[i];
          if (c >= '0' && c <= '9') {
              push(c - '0');
          }
          else {
              int num2 = pop();
              int num1 = pop();
              push(calc(num1, num2, c));
          }
      }
      return pop();
  }
  ```
