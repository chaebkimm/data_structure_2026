# 자료구조 - 요약

14주차 – 이진 탐색 트리 코드

## 목차

- 배열에서 데이터를 찾는 두 가지 방법
- 복습 - 트리 노드 만들기
- 이진 탐색 트리 만들기
- 이진 탐색 트리에서 데이터 찾기
- 이진 탐색 트리에 데이터 추가하기
- 이진 탐색 트리의 데이터 삭제하기

## 배열에서 데이터 찾기

- 처음 데이터부터 마지막 데이터까지 확인한다. 
- 데이터를 찾으면 인덱스를 반환한다.
- 데이터를 못 찾으면 `-1`을 반환한다.

## 배열에서 데이터 찾는 C 코드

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

## 범위를 반씩 나눠가며 찾기

- 가정 - 중복 없이 오름차순으로 정렬되어 있다.
- 범위에 데이터가 없으면 `-1`을 반환한다. 
- 가운데 있는 데이터를 찾는 데이터와 비교한다. 
- 찾는 데이터와 같으면 인덱스를 반환한다.
- 찾는 데이터가 더 작으면 범위를 작은 쪽 반으로 좁힌다.
- 찾는 데이터가 더 크면 범위를 큰 쪽 반으로 좁힌다. 

## 범위를 반씩 나눠가며 찾는 C 코드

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

## 트리 노드 만들기

- 노드에는 데이터와 왼쪽 자식과 오른쪽 자식을 저장한다. 
- 자식이 없으면 `-1`을 저장한다. 
- 노드들은 배열 리스트에 저장한다. 
- 새로운 노드를 만들면 배열 리스트에 추가하고 인덱스를 반환한다. 
- 배열 리스트가 가득 차 있으면 `-1`을 반환한다.

## 트리 노드를 만드는 C 코드

```c
struct Tree_Node {
    int data;
    int left;
    int right;
};

struct Tree_Node nodes[CAP];
int size = 0;

int new_n(int v, int l, int r) {
    if (size == CAP) { return -1; }
    int i = size++;
    nodes[i].data = v;
    nodes[i].left = l;
    nodes[i].right = r;
    return i;
}
```

## 이진 탐색 트리 만들기

- 가정 - 중복 없이 오름차순으로 정렬되어 있고, `nodes` 공간이 충분하다.
- 범위가 비었으면 `-1`을 반환한다.
- 왼쪽과 오른쪽 범위에서 트리를 만들고, 자식은 각 루트로, 데이터는 가운데로 하는 노드를 만들어 인덱스를 반환한다.

## 이진 탐색 트리 만들기 C 코드

```c
int conv_bst(int lo, int hi) {
    if (lo > hi) { return -1; }
    int mid = (lo + hi) / 2;
    int l = conv_bst(lo, mid - 1);
    int r = conv_bst(mid + 1, hi);
    return new_n(arr[mid], l, r);
}
```

## 데이터의 해당 자리 찾기

- 루트가 저장된 주소에서 찾기 시작한다.
- 현재 노드가 존재하고, 찾는 데이터가 아닌 동안 반복한다.
- 찾는 데이터가 더 작으면 왼쪽 자식으로 이동한다.
- 더 크면 오른쪽 자식으로 이동한다.
- 반복이 끝나면 데이터에 해당하는 현재 주소를 반환한다.

## 주소를 다루는 C 문법

- `int *ptr;`은 `int`가 저장된 주소를 기록하는 변수 `ptr`을 만든다.
- `&nodes[i].left`는 왼쪽 자식이 저장된 주소다. 
- `*ptr`은 주소 `ptr`에 저장된 숫자다.
- 함수 이름 앞의 `int *`은 주소를 반환한다는 뜻이다.

## 데이터의 해당 자리 찾는 C 코드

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
```

## 탐색 트리에 데이터 추가하기

- 트리에서 데이터에 해당하는 자리의 주소를 찾는다. 
- 데이터가 트리에 있으면 추가하지 않는다.
- 없으면 추가할 데이터로 새 노드를 만들어 그 자리에 저장한다.

## 주소로 가서 값을 저장하는 C 문법

- `int`가 저장된 주소를 기록하는 변수 `ptr`에서, `*ptr`에 값을 대입하면 저장된 숫자가 바뀐다.

## 탐색 트리에 데이터 추가 C 코드

```c
void bst_add(int *root, int val) {
    int *ptr = bst_search(root, val);
    if (*ptr != -1) { return; }
    *ptr = new_n(val, -1, -1);
}
```

## 탐색 트리의 데이터 삭제하기

- 자리가 비어 있으면 삭제하지 않는다.
- 노드에 자식이 없으면 해당 자리에 `-1`을 저장한다.
- 자식이 하나면 해당 자리에 자식을 저장한다.
- 자식이 둘이면 데이터를 바로 다음 데이터로 바꾸고, 그 데이터가 있던 노드를 대신 삭제한다.
- 바로 다음 데이터는 오른쪽 자식에서 왼쪽 끝까지 내려가서 찾는다.

## 탐색 트리의 데이터 삭제 C 코드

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