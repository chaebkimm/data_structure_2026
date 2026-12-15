# 자료구조 - 요약

15주차 – 왼쪽으로 기울어진 레드 블랙 트리 코드

## 목차

- 복습 - 왼쪽으로 기울어진 레드 블랙 트리
- 레드 블랙 트리 노드 만들기
- 노드 색깔이 빨간색인지 확인하기
- 왼쪽으로 돌리기
- 오른쪽으로 돌리기
- 가운데 노드 올리기
- 데이터 추가하는 방법
- 데이터 추가할 자리 찾기
- 데이터 추가 후 노드 고치기
- 데이터 추가하기

## 복습 - 왼쪽으로 기울어진 레드 블랙 트리

- 레드 블랙 트리의 규칙은 루트는 검은색이고, 다른 노드들 중 빨간색은 부모와 한 묶음으로 취급한다는 것이다. 
- 빨간 노드가 연달아 올 수 없게 하여 묶음에 들어 있는 노드 숫자를 제한한다.
- 묶음 기준으로 모든 리프가 같은 층에 있다.
- 왼쪽으로 기울어진 레드 블랙 트리의 규칙은 빨간 자식이 왼쪽에만 있다는 것이다. 

## 레드 블랙 트리 노드 만들기

- 노드에는 데이터와 왼쪽 자식과 오른쪽 자식을 저장한다. 
- 자식이 없으면 `-1`을 저장한다. 
- 노드가 빨간색인지 여부를 저장한다.
- 노드들은 배열 리스트에 저장한다. 
- 새로운 노드를 만들면 배열 리스트에 추가하고 인덱스를 반환한다.
- 새로운 노드는 부모에 붙일 것이므로 빨간색으로 만든다.
- 노드 리스트가 가득 차서 새로운 노드를 못 만들면 `-1`을 반환한다. 

## 트리 노드를 만드는 C 코드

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
```

## 노드 색깔이 빨간색인지 확인하기

- 빨간색은 부모 노드에 붙어 있음을 의미한다.
- 노드가 없으면 거짓임을 반환한다.
- 노드가 있으면 색깔이 빨간색인지를 반환한다.
- 왼쪽 자식, 오른쪽 자식, 왼쪽 자식의 왼쪽 자식을 확인하는 함수도 만든다.
- `red_l`과 `red_r`은 현재 노드가 있을 때, `red_ll`은 왼쪽 자식까지 있을 때 호출한다.

## 노드 색깔이 빨간색인지 확인하는 C 코드

```c
int is_red(int i) { 
    return i != -1 && nodes[i].red; 
}

int red_l(int *ptr) { 
    return is_red(nodes[*ptr].left); 
}

int red_r(int *ptr) { 
    return is_red(nodes[*ptr].right); 
}

int red_ll(int *ptr) { 
    return red_l(&nodes[*ptr].left); 
}
```

## 왼쪽으로 돌리기

- 노드의 오른쪽에만 빨간 자식이 있는 경우 규칙을 지키기 위해서 노드와 오른쪽 자식을 왼쪽으로 돌린다.
- 노드와 기존 오른쪽 자식의 색깔을 서로 맞바꾸고, 노드를 기존 오른쪽 자식의 왼쪽 자식으로 삼는다.
- 기존 오른쪽 자식의 원래 왼쪽 자식은 노드의 오른쪽 자식으로 삼는다. 
- 노드의 인덱스가 저장된 변수의 주소를 받고, 서브 트리의 루트를 바꿀 수 있다.

## 왼쪽으로 돌리는 C 코드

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
```

## 오른쪽으로 돌리기

- 노드의 왼쪽에 빨간 자식이 있고, 빨간 자식의 왼쪽에 또 빨간 손자가 있을 때, 오른쪽으로 돌려서 색깔을 바꿀 준비를 한다.
- 노드와 왼쪽 자식의 색깔을 서로 맞바꾸고, 노드를 기존 왼쪽 자식의 오른쪽 자식으로 삼는다. 
- 기존 왼쪽 자식의 원래 오른쪽 자식은 노드의 왼쪽 자식으로 삼는다. 

## 오른쪽으로 돌리는 C 코드

```c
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
```

## 가운데 노드 올리기

- 노드의 자식들이 모두 빨간색일 경우, 자식들의 색깔을 검은색으로 바꾸고, 노드의 색깔은 빨간색으로 바꾼다.
- 결과적으로 붙어 있던 세 노드가 분리되고, 가운데 노드는 부모에 붙게 된다. 

## 가운데 노드를 올리는 C 코드

```c
void eject_middle(int *ptr) {
    int i = *ptr;
    int l = nodes[i].left;
    int r = nodes[i].right;
    nodes[i].red = 1;
    nodes[l].red = 0;
    nodes[r].red = 0;
}
```

## 데이터 추가하는 방법

- 비어 있는 자리가 있으면 노드를 만들어서 그 자리에 저장한다.
- 트리에 이미 그 데이터가 있으면 데이터를 추가하지 않는다. 
- 데이터가 없으면 노드를 만들어서 이진 탐색 트리를 따라 적절한 자리에 저장한다. 
- 후손부터 조상 방향으로 트리를 고친다.

## 비어 있는 자리에 추가하는 C 코드

```c
void add_at(int *ptr, int val) {
    int i = *ptr;
    if (i == -1) {
        *ptr = new_node(val);
        return;
    }
```

아래 두 코드가 `add_at`의 나머지다. 

## 데이터 추가할 자리 찾기

- 추가할 데이터를 현재 노드와 비교한다.
- 추가할 데이터가 현재 노드와 같으면 추가를 하지 않고 종료한다.
- 추가할 데이터가 현재 노드보다 작으면 왼쪽 자식 트리에서 추가한다.
- 추가할 데이터가 현재 노드보다 크면 오른쪽 자식 트리에서 추가한다.

## 데이터 추가할 자리를 찾는 C 코드

```c
    if (val == nodes[i].data) { 
        return; 
    } else if (val < nodes[i].data) {
        add_at(&nodes[i].left, val);
    } else {
        add_at(&nodes[i].right, val);
    }
```

## 데이터 추가 후 노드 고치기

- 리프에서 루트로 가면서 노드를 고친다. 
- 빨간 자식이 오른쪽에만 있으면 왼쪽으로 돌린다.
- 빨간 자식이 왼쪽에 있고 빨간 자식의 왼쪽에 빨간 자식이 또 있으면 오른쪽으로 돌린다.
- 왼쪽과 오른쪽이 모두 빨간 자식이면 자식은 검은색으로 색깔을 바꾸고, 노드를 빨간색으로 만든다.

## 노드를 고치는 C 코드

```c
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
```

## 데이터 추가하기

- 루트 변수의 주소와 추가할 데이터를 입력받는다.
- 앞에서 만든 함수로 트리에 데이터를 저장한다.
- 노드를 만들지 못하면 트리가 비어 있을 수 있다.
- 루트에는 부모가 없어서 위에 붙일 수 없으므로 색깔을 검은색으로 만든다.

## 데이터 추가하는 C 코드

```c
void add_val(int *root, int val) {
    add_at(root, val);
    if (*root == -1) { return; }
    nodes[*root].red = 0;
}

int main(void) {
    int root = -1;
    add_val(&root, 10);    
}
```
