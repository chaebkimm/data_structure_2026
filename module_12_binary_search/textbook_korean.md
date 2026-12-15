# 12장. 이진 탐색과 이진 탐색 트리

데이터를 찾으려면 찾는 값이 어디에 있을 수 있는지 판단해야 한다. 정렬된 배열에서는 찾는 값과 가운데 값을 비교해 탐색 범위의 한쪽을 제외할 수 있다. 이진 탐색 트리에서는 자식 연결이 같은 구분을 나타낸다. 각 노드의 값보다 작은 데이터는 왼쪽 서브 트리에, 큰 데이터는 오른쪽 서브 트리에 둔다. 자식 연결을 따라가면 찾는 값을 만나거나 그 값이 들어갈 자리에 이른다. 새 값은 다른 데이터를 옮기지 않고 그 자리에 연결할 수 있다.

## 논리적으로 생각해 보기

### 배열에서 어느 칸까지 찾아야 할까?

배열의 값을 하나씩 찾는 값과 비교한다. 값들이 아무 순서로 놓여 있다면 한 칸의 값이 다르다는 사실만으로는 다른 칸에 무엇이 있는지 알 수 없다. 따라서 어느 칸도 건너뛸 수 없고, 모든 칸을 확인해야 찾는 값이 없다고 판단할 수 있다.

### 가운데 값을 확인하면 어느 쪽을 빼도 될까?

배열이 오름차순이면 가운데 칸 앞의 값은 모두 가운데 값보다 작거나 같고, 뒤의 값은 모두 가운데 값보다 크거나 같다. 찾는 값이 가운데 값보다 크면 그 앞의 어느 값보다도 크므로 오른쪽에서 탐색을 계속한다. 찾는 값이 가운데 값보다 작으면 왼쪽에서 탐색을 계속한다.

### 트리에서는 어느 자식으로 내려갈까?

이진 탐색 트리의 어느 노드에서든 왼쪽 서브 트리의 값은 모두 현재 노드의 값보다 작고, 오른쪽 서브 트리의 값은 모두 크다. 현재 노드의 값은 배열의 가운데 값과 같은 역할을 한다. 한 번 비교해서 값이 같으면 탐색이 끝나고, 다르면 찾는 값이 있을 수 있는 서브 트리가 하나로 좁혀진다. 현재 노드의 값과 같은 데이터는 어느 쪽에도 들어갈 수 없으므로 서로 다른 값은 각각 한 번만 저장한다.

### 정렬된 배열로 어떻게 균형 잡힌 트리를 만들까?

중복된 값이 없는 정렬된 배열에서 가운데 값을 골라 트리의 root로 삼는다. 그 앞의 값은 모두 가운데 값보다 작고 그 뒤의 값은 모두 크므로 이진 탐색 트리의 순서가 지켜진다. 앞쪽과 뒤쪽에 남는 값의 개수 차이는 하나를 넘지 않아 트리가 균형을 이룬다. 앞쪽 범위로 왼쪽 서브 트리를 만들고 뒤쪽 범위로 오른쪽 서브 트리를 만들 때도 비어 있지 않은 각 범위에 같은 규칙을 적용한다.

### 트리 탐색은 어디에서 끝날까?

root 자리에서 시작해 노드마다 비교 결과에 따라 자식으로 내려간다. 탐색은 찾는 값이 있는 노드에 이르거나 연결이 비어 있을 때 끝난다. 빈 연결에 이르면 다른 서브 트리는 앞선 비교에서 이미 모두 제외했으므로 찾는 값은 트리에 없다. 그 빈자리가 바로 찾던 값을 넣을 수 있는 유일한 자리다. 처음부터 트리가 비어 있으면 그 자리는 root 자리다.

### 새 값은 어디에 넣을까?

먼저 넣으려는 값을 트리에서 찾는다. 각 값은 한 번만 저장하므로 같은 값이 이미 있으면 아무것도 추가하지 않는다. 찾지 못하면 빈 연결에서 탐색이 끝나므로 그 자리에 새 값을 담은 노드를 연결한다.

### 모든 노드를 어떤 순서로 읽을까?

inorder 순회에서는 왼쪽 서브 트리, 현재 노드, 오른쪽 서브 트리 순으로 읽고, 각 서브 트리 안에서도 같은 순서를 따른다. 따라서 root의 값을 읽기 전에 그보다 작은 값을 모두 읽고, 그 뒤에 큰 값을 모두 읽는다. 모든 서브 트리에서도 같은 관계가 성립하므로 전체 값이 오름차순으로 나온다.

### 자식이 없거나 하나뿐인 노드를 어떻게 지울까?

지울 노드를 가리키던 연결이 그 자식을 가리키게 한다. 지울 노드가 리프라면 그 연결을 끊는다. 자식이 한 단계 올라가도 그 자식과 그 아래의 값들은 위쪽의 각 노드를 기준으로 원래 있던 쪽에 남으므로 트리의 순서가 유지된다. root에도 같은 규칙을 적용한다. 자식이 하나면 그 자식이 새 root가 되고, 하나뿐인 노드를 지우면 트리가 빈다.

### 자식이 둘인 노드의 값은 무엇으로 바꿀까?

대신 넣을 값은 왼쪽 서브 트리의 모든 값보다 크고, 오른쪽 서브 트리에 남을 어느 값보다도 작아야 한다. 오른쪽 서브 트리의 가장 작은 값이 이 조건을 만족한다. 그 서브 트리의 root에서 왼쪽 자식만 따라가면 그 값이 있는 노드에서 멈춘다. 이 노드가 지울 노드의 inorder 후속 노드다. 그 값을 지울 노드에 복사한 다음, 값을 가져온 노드를 원래 자리에서 지운다. 후속 노드는 오른쪽 서브 트리에서 가장 작은 값을 가지므로 왼쪽 자식이 없다. 오른쪽 자식은 있을 수 있으므로 자식이 없거나 하나일 때의 규칙으로 지운다.

## 효율 계산해 보기

### 배열에서 값을 찾을 때 몇 번 비교할까?

탐색에 든 일을 재려면 배열의 값을 몇 번 확인하는지 센다. 값이 n개인 배열을 한 칸씩 확인하면 최대 n칸을 읽는다. 찾는 값이 마지막 칸에 있거나 배열에 없으면 n칸 모두 읽어야 한다. 정렬된 배열에서는 가운데 값을 확인해 찾는 값과 다를 때마다 남는 범위가 절반 이하로 줄어든다. 이렇게 k번 좁히면 남는 값은 최대 n/2ᵏ개다. 2ᵏ이 n보다 커지면 한 개도 남지 않으므로 비어 있지 않은 배열에서는 가운데 값을 최대 ⌊log₂ n⌋ + 1번 확인한다.

### 트리에서 탐색 경로의 길이는 무엇에 따라 달라질까?

트리에서는 탐색 경로에서 방문한 노드의 수를 센다. 비어 있지 않은 트리에서 root부터 가장 먼 리프까지 연결이 h개이면 그 경로의 노드는 h + 1개다. 따라서 높이가 h인 트리에서 가장 긴 탐색은 h + 1개의 노드를 방문한다. 정렬된 배열에서 가운데 값을 골라 만든 균형 트리는 한 층 내려갈 때마다 남는 값의 수가 절반 이하로 줄어든다. 따라서 높이는 약 log₂ n이고, 확인하는 값의 수는 원래 배열에서 이진 탐색을 할 때와 같다. 빈 트리에 서로 다른 값을 오름차순으로 하나씩 넣으면 새 값은 매번 바로 전에 넣은 노드의 오른쪽 자식이 된다. 이렇게 노드가 한 줄로 이어지면 최대 n개의 노드를 방문한다.

### 새 값을 넣는 데 얼마나 많은 일이 필요할까?

배열과 트리 모두 먼저 새 값이 들어갈 자리를 찾는다. 정렬된 배열에서는 그 자리를 빨리 찾아도 새 값보다 큰 값을 모두 한 칸씩 뒤로 옮겨야 한다. 값이 n개면 최대 n개를 옮긴다. 트리에서는 빈자리를 찾은 뒤 새 리프를 연결하는 데 드는 일이 일정하다. 값을 지울 때도 먼저 그 값이 있는 노드를 찾는다. 자식이 둘이면 오른쪽 서브 트리에서 후속 노드를 찾을 때까지 더 내려간다. 후속 노드의 값을 복사하고 연결을 바꾸는 데 드는 일은 일정하다. 삽입과 삭제 모두 한 경로만 따라가므로 최악의 경우 작업량은 균형 트리에서 log₂ n에, 한 줄로 이어진 트리에서 n에 비례한다. 값을 넣거나 지울 때도 균형을 유지하려면 별도의 규칙이 필요하다.

### 트리를 만드는 데 필요한 일과 공간은 얼마나 될까?

정렬된 배열로 균형 트리를 만들 때 범위를 나누는 동안 각 값은 정확히 한 번 가운데 값으로 선택된다. 그 값으로 노드를 만들고 왼쪽과 오른쪽 서브 트리를 연결하는 데 드는 일은 일정하다. 따라서 값이 n개면 전체 작업량은 n에 비례한다. 배열이 이미 정렬되어 있어 가운데 위치만 찾으면 되므로 값끼리 비교할 필요도 없다. 실습 코드에서는 노드 풀에 `CAP`개의 슬롯을 미리 마련한다. 트리를 만들 때 값마다 슬롯 하나를 배정하고, 그 안에 값과 두 자식의 인덱스를 저장한다. 노드를 지워도 슬롯은 배정된 채로 남으므로 배정한 슬롯 수가 현재 트리의 노드 수보다 클 수 있다.

## 용어 정리

### 선형 탐색

찾는 값을 만나거나 범위의 끝에 이를 때까지 값을 하나씩 차례로 확인하는 탐색이다.

### 찾는 값

탐색으로 찾으려는 데이터다.

### 오름차순

각 값이 바로 앞의 값보다 크거나 같은 순서다. 같은 값이 여러 번 나올 수 있다.

### 이진 탐색

정렬된 범위의 가운데 값과 찾는 값을 비교해 탐색 범위를 좁히는 방법이다.

### 범위

배열에서 찾는 값이 아직 남아 있을 수 있는 부분이다.

### 이진 탐색 트리

각 노드에서 그보다 작은 값은 왼쪽 서브 트리에, 큰 값은 오른쪽 서브 트리에 두는 이진 트리다.

### 순서 규칙

각 노드에서 그 값보다 작은 값은 왼쪽 서브 트리에, 큰 값은 오른쪽 서브 트리에 두는 규칙이다. 정렬된 배열에는 같은 값이 여러 번 나올 수 있다. 이진 탐색 트리에서는 이 규칙에 따라 같은 값을 한 번만 저장한다.

### 균형 트리

같은 수의 값을 저장하는 트리 중에서 높이가 최솟값에 가까운 트리다. 값이 n개이면 그 높이는 약 log₂ n이다.

### 한 줄로 이어진 트리

각 노드의 자식이 많아야 하나인 트리다. 값이 n개이면 높이는 n − 1이다.

### 탐색 경로

root에서 탐색을 시작한 뒤 비교 결과에 따라 차례로 방문하는 노드들이 이루는 경로다.

### 높이

root에서 가장 먼 리프까지 따라가는 자식 연결의 수다.

### 빈 연결

root 변수나 자식 필드에 `-1`이 저장된 자리다. 탐색에서 값을 찾지 못하면 이 자리의 주소를 반환한다. 새 값을 넣을 때는 그 자리에 새 노드의 인덱스를 쓴다.

### inorder

왼쪽 서브 트리, 현재 노드, 오른쪽 서브 트리 순으로 방문하는 방법이다.

### inorder 후속 노드

inorder에서 현재 노드 바로 다음에 방문하는 노드다. 오른쪽 서브 트리가 있으면 그 서브 트리의 가장 왼쪽 노드가 후속 노드다.

### 노드 풀

트리의 노드를 저장하는 고정 크기 배열 `nodes`다. `nodes_size`는 지금까지 배정한 슬롯의 개수다.

### 슬롯

노드 풀에서 노드 하나를 저장할 수 있는 한 칸이다.

### 사용 중인 범위

배열에서 현재 사용 중인 부분이다.

## 규칙

### 배열에서 찾는 값은 어느 칸에 남아 있을 수 있을까?

가운데 값과 비교할 때마다 탐색 범위에는 양 끝 칸이 모두 포함된다. 찾는 값이 배열에 있다면 그 범위 안에 있다. 배열이 정렬되어 있으므로 가운데 값이 찾는 값과 다르면 그 칸과 제외할 쪽의 나머지 칸을 함께 빼도 된다. 양 끝 인덱스가 같으면 한 칸이 남아 있다. 시작 인덱스가 마지막 인덱스보다 커지면 범위가 빈다.

### 자식으로 내려갈 때 앞에서 정한 범위는 어떻게 될까?

오른쪽으로 내려가면 현재 값이 하한이 되어 그보다 큰 값만 들어갈 수 있다. 왼쪽으로 내려가면 현재 값이 상한이 되어 그보다 작은 값만 들어갈 수 있다. 자식으로 내려갈 때마다 허용되는 값의 범위가 좁아진다. 트리에 없는 값을 찾다가 빈 자식 자리에 이르면 찾던 값은 경로에 있는 모든 조상이 정한 범위를 만족한다. 따라서 그 자리에 새 값을 넣어도 트리 전체의 순서가 유지된다.

### 어느 노드 인덱스를 따라가도 될까?

인덱스가 0 이상이고 `nodes_size`보다 작은 슬롯은 이미 배정되어 있다. root와 자식 연결에는 배정된 슬롯의 인덱스 또는 빈자리를 뜻하는 `-1`이 들어간다. 서브 트리를 만들 때는 두 자식의 인덱스를 먼저 구한 뒤 부모의 슬롯을 배정한다. 새 리프도 다음 빈칸에 저장하므로 기존 노드의 인덱스가 유지된다. 삭제로 트리에서 떨어져 나간 노드의 슬롯은 배정된 채로 남는다. 따라서 root에서 연결을 따라가며 센 노드의 수는 `nodes_size`보다 작을 수 있다. 풀을 초기화하면 이전 트리의 인덱스와 연결은 더 이상 사용하지 않는다.

## 코딩 계획

### 사용 중인 칸을 어떻게 차례로 확인할까?

`front`부터 `rear`까지 양 끝 칸을 포함해 한 칸씩 찾는 값과 비교한다. 값이 처음 일치한 칸의 배열 인덱스를 반환한다. 마지막 칸까지 확인해도 일치하는 값이 없으면 `-1`을 반환한다.

### 탐색 범위를 어떻게 좁힐까?

`front`와 `rear`를 지역 변수에 복사해 탐색 범위의 시작 인덱스와 마지막 인덱스로 쓴다. 시작 인덱스가 마지막 인덱스보다 작거나 같은 동안 가운데 값과 찾는 값을 비교한다. 같으면 가운데 인덱스를 반환한다. 다르면 두 끝 중 하나를 가운데 칸 너머로 옮겨 반복할 때마다 범위를 줄인다. 두 끝이 엇갈리면 `-1`을 반환한다.

### 새 노드 하나를 어떻게 저장할까?

먼저 노드 풀에 빈칸이 있는지 확인한다. 첫 빈칸을 배정해 값과 두 자식의 인덱스를 저장하고, 배정한 슬롯의 인덱스를 반환한다. 풀이 가득 차 있으면 `-1`을 반환한다.

### 서브 트리를 만드는 호출은 무엇을 반환할까?

주어진 범위로 만든 서브 트리의 root 인덱스를 반환한다. 범위가 비어 있으면 슬롯을 쓰지 않고 `-1`을 반환한다. 비어 있지 않은 범위의 값들은 중복 없이 오름차순이어야 하고, 풀에는 그 값을 모두 담을 만큼 빈칸이 있어야 한다. 재귀 호출로 왼쪽과 오른쪽 서브 트리의 슬롯을 먼저 배정한 뒤 부모의 슬롯을 배정한다. 도중에 빈칸이 다 떨어지면 이미 배정한 슬롯은 풀에 그대로 남고 호출은 `-1`을 반환한다.

### 탐색 경로를 어떻게 따라갈까?

`bst_search(&root, val)`은 root 인덱스가 저장된 주소에서 시작한다. 현재 연결의 주소를 `ptr`에 두면 `*ptr`로 그 연결에 저장된 인덱스를 읽을 수 있다. 인덱스가 `-1`이거나 현재 노드의 값이 찾는 값과 같으면 멈춘다. 다르면 비교 결과에 따라 왼쪽이나 오른쪽 자식 연결의 주소로 옮긴다. 어느 경우든 탐색이 끝난 연결의 주소를 반환한다. 그 주소에서 읽은 값은 찾은 노드의 인덱스이거나 빈자리를 뜻하는 `-1`이다.

### 새 값을 넣을 때 어느 연결을 기억할까?

`bst_add`는 `bst_search`를 호출해 탐색이 끝난 연결의 주소를 받는다. 그 연결에 노드 인덱스가 있으면 같은 값이 이미 있으므로 호출을 끝낸다. 연결이 비어 있으면 `new_node`로 리프를 만들고 그 인덱스를 `*ptr`에 쓴다. 빈 트리에서는 기억한 주소가 root 변수의 주소이므로 새 노드가 root가 된다. 풀이 가득 차 있으면 `new_node`가 `-1`을 반환해 연결은 그대로 비어 있다. `bst_add`는 값을 반환하지 않으므로 삽입 뒤에는 탐색으로 결과를 확인할 수 있다.

### 모든 노드를 어떻게 순서대로 방문할까?

서브 트리의 root 인덱스를 받아 시작한다. 빈 연결을 뜻하는 `-1`이면 즉시 호출을 끝낸다. 그렇지 않으면 왼쪽 자식의 인덱스로 같은 함수를 호출한 뒤 현재 노드의 값을 읽고, 오른쪽 자식의 인덱스로 같은 함수를 호출한다. 실습 코드에서는 값을 읽는 데까지만 구현한다. 읽은 값을 어떻게 처리할지는 정해 두지 않았다.

### 노드를 가리키는 연결로 그 노드를 어떻게 지울까?

값으로 노드를 지울 때는 `bst_search`가 반환한 주소를 `bst_delete`에 넘긴다. root를 지울 때는 `&root`를 바로 넘길 수 있다. 연결이 비어 있으면 호출을 끝낸다. 왼쪽 자식이 없으면 그 연결에 오른쪽 자식의 인덱스를 쓴다. 리프라면 그 값이 `-1`이다. 왼쪽 자식만 있으면 그 인덱스를 쓴다. 자식이 둘이면 오른쪽 자식 연결의 주소를 `next`에 두고, 왼쪽 자식이 있는 동안 왼쪽 연결의 주소로 옮긴다. 멈춘 곳이 후속 노드다. 그 값을 원래 노드에 복사한 뒤 `bst_delete(next)`를 호출한다. 후속 노드에는 왼쪽 자식이 없으므로 오른쪽 자식이 그 자리를 이어받을 수 있다. 트리에서 떨어져 나간 노드의 슬롯은 배정된 채로 남는다.

## 새로운 C 문법 설명

### 정수 나눗셈은 어느 가운데 칸을 고를까?

범위가 비어 있지 않으면 `(low + high) / 2`의 두 인덱스는 모두 0 이상이다. 정수 나눗셈은 소수 부분을 버리므로 여기서는 나눈 값을 내림한 인덱스를 얻는다. 칸 수가 홀수면 정확히 가운데 칸이고, 짝수면 가운데 두 칸 중 앞 칸이다.

### 증가하기 전의 개수가 왜 새 노드의 인덱스일까?

`nodes_size++`처럼 변수 이름 뒤에 `++`를 쓰면 식의 값은 변수가 증가하기 전의 값이다. 슬롯 번호는 `0`부터 시작하므로 지금까지 배정한 슬롯의 개수가 곧 첫 빈칸의 인덱스다. 그 칸을 배정하고 나면 하나 늘어난 `nodes_size`가 다시 다음 빈칸의 인덱스가 된다.

### 자식 연결을 읽으면 다음 위치를 어떻게 알 수 있을까?

`*ptr`에 현재 노드의 인덱스가 들어 있으면 `nodes[*ptr].right`는 그 노드의 오른쪽 자식 연결이다. `ptr = &nodes[*ptr].right;`를 실행하면 `ptr`이 그 자식 연결을 가리킨다. 이제 `*ptr`로 읽는 값은 오른쪽 자식의 인덱스이거나 빈 연결을 뜻하는 `-1`이다. 왼쪽으로 내려갈 때도 같은 방법으로 `left` 필드의 주소를 쓴다. 반복 조건의 `&&`는 먼저 `*ptr != -1`을 검사한다. 이 조건이 참일 때만 `nodes[*ptr].data`를 읽는다.

### 변수에 연결의 주소를 어떻게 기억할까?

`int *`는 정수가 저장된 주소를 담는 포인터 형식이다. `bst_search`의 반환형이 `int *`이므로 `int *ptr = bst_search(&root, val);`로 탐색이 끝난 연결의 주소를 기억할 수 있다. `ptr`에 다른 주소를 대입하면 어느 연결을 가리킬지가 바뀐다. `*ptr`에 새 인덱스를 대입하면 가리키고 있는 연결에 그 인덱스가 저장된다. 이 방법으로 삽입과 삭제는 root 변수와 부모의 자식 필드를 같은 방식으로 바꿀 수 있다.

### `value`를 왜 `void`로 형 변환할까?

`inorder_traversal`은 노드에서 읽은 값을 `value`에 담는다. `(void)value;`는 `value`를 읽고 그 결과를 버린다. 이렇게 쓰면 읽은 값을 더 사용하지 않는 것이 의도된 동작임을 컴파일러에 알릴 수 있다.

## C 구현

### 배열에 저장된 데이터

```c
/*
 * Searching sorted data three ways: linear search, binary search,
 * and a binary search tree (BST) built from the same array.
 *
 * The tree uses no malloc. Its nodes live in a fixed array (nodes[]) and
 * refer to each other by index, not by pointer; -1 means "no node".
 * Insertion and removal use a pointer only to remember which link to change.
 */

enum { CAP = 12 };                    // capacity of arr[] and of the node pool

int arr[CAP] = {1, 3, 5, 7, 9, 11};   // sorted ascending; unused slots are 0
int front = 0, rear = 5;              // valid data is arr[front..rear], inclusive
```

### 선형 탐색

```c
/*
 * Linear search: check each element from front to rear, in order.
 * Returns the index of target in arr[], or -1 if it is not there.
 * Works on unsorted data too.
 */
int linear_search(int target) {
    for (int i = front; i <= rear; i++) {
        if (arr[i] == target) { return i; }
    }
    return -1;                        // checked every element: not found
}
```

### 이진 탐색

```c
/*
 * Binary search: compare with the middle element and discard the half
 * that cannot contain target. Requires arr[] to be sorted ascending.
 * Returns the index of target in arr[], or -1 if it is not there.
 */
int binary_search(int target) {
    int low = front;                  // if target is present, it is in arr[low..high]
    int high = rear;
    while (low <= high) {             // the range still has elements
        int mid = (low + high) / 2;   // middle index (rounds down)
        if (target == arr[mid]) {
            return mid;
        } else if (target < arr[mid]) {
            high = mid - 1;           // target can only be in the left half
        } else {
            low = mid + 1;            // target can only be in the right half
        }
    }
    return -1;                        // the range became empty: not found
}
```

### 트리 노드

```c
/*
 * One tree node. left and right are indexes into nodes[], not pointers;
 * -1 means there is no child on that side.
 */
struct Tree_Node {
    int data;
    int left;
    int right;
};

struct Tree_Node nodes[CAP];          // node pool: every node of the tree lives here
int nodes_size = 0;                   // nodes used so far, which is also the next free slot

/*
 * Take the next free slot in nodes[] and fill it in.
 * Returns the new node's index, or -1 if the pool is full.
 */
int new_node(int val, int l, int r) {
    if (nodes_size == CAP) { return -1; }
    int i = nodes_size++;             // use slot i, then advance the counter
    nodes[i].data = val;
    nodes[i].left = l;
    nodes[i].right = r;
    return i;
}
```

### 이진 탐색 트리 만들기

```c
/*
 * Build a balanced BST from the sorted range arr[low..high].
 * The middle element becomes the root, the elements before it form the
 * left subtree, and the elements after it form the right subtree.
 * Returns the index of the subtree's root, or -1 for an empty range.
 *
 * Requires:
 *   - arr[low..high] is strictly increasing (sorted, no duplicates).
 *     A repeated value would get two nodes.
 *   - nodes[] has a free slot for every element in the range. With fewer,
 *     the build returns -1 and uses up the slots that were left.
 *
 * Children are created before their parent (post-order), so the root of
 * the whole tree is the last node created. Keep the returned index:
 *     int root = convert_bst(front, rear);
 */
int convert_bst(int low, int high) {
    if (low > high) { return -1; }         // empty range -> empty subtree
    int mid = (low + high) / 2;
    int l = convert_bst(low, mid - 1);     // values smaller than arr[mid]
    int r = convert_bst(mid + 1, high);    // values larger than arr[mid]
    return new_node(arr[mid], l, r);
}
```

### 이진 탐색 트리에서 값 찾기

```c
/*
 * Search a BST for val. root is the address of the link that leads to the
 * tree's root: usually the variable that holds the root index, as in
 * bst_search(&root, val).
 * Smaller values are in the left subtree and larger values in the right,
 * so each comparison moves one level down the tree.
 * Returns the address of the link where the search ends: the link that
 * leads to val's node, or the empty link where val belongs. So
 * *bst_search(&root, val) is the index of val's node, or -1 if val is
 * not there.
 */
int *bst_search(int *root, int val) {
    int *ptr = root;
    /* stop searching if the node is empty or the value is found */
    while (*ptr != -1 && val != nodes[*ptr].data) {
        if (val < nodes[*ptr].data) {
            ptr = &nodes[*ptr].left;
        } else {
            ptr = &nodes[*ptr].right;
        }
    }
    return ptr;
}
```

### 이진 탐색 트리에 값 넣기

```c
/*
 * Insert val into a BST. root is the address of the link that leads to the
 * tree's root: usually the variable that holds the root index, as in
 * bst_add(&root, val). An empty tree needs no special case, because the
 * new node's index is stored through that address.
 * Nothing is returned. If val is already in the tree, or the node pool is
 * full, the tree is left unchanged; use bst_search to check afterwards.
 */
void bst_add(int *root, int val) {
    int *ptr = bst_search(root, val);  // find the link that leads to val's node
    if (*ptr != -1) { return; }        // val is already in the tree: do nothing
    // *ptr == -1 here: this is the empty link where val belongs.
    *ptr = new_node(val, -1, -1);
}
```

### inorder 순회

```c
/*
 * Inorder traversal of the BST whose root is node i: the left subtree,
 * then the node, then the right subtree. Reads the values in ascending
 * order. Put whatever should be done with each value where it is read.
 */
void inorder_traversal(int i) {
    if (i == -1) { return; }              // empty subtree: nothing to read
    inorder_traversal(nodes[i].left);
    int value = nodes[i].data;            // the next value in ascending order
    (void)value;                          // nothing is done with it yet
    inorder_traversal(nodes[i].right);
}
```

### 이진 탐색 트리에서 값 지우기

```c
/*
 * Remove the node that the link *ptr leads to. ptr is the address of that
 * link: a parent's left or right field, or the variable that holds the
 * root index, as in bst_delete(&root). Does nothing if the link is empty.
 *
 * With at most one child, the link is redirected to that child, or to -1
 * if there is none. With two children, the node takes the value of its
 * inorder successor, the leftmost node of its right subtree, and the
 * successor is removed instead. The successor has no left child, so the
 * first case removes it.
 *
 * The removed node's slot stays in the pool and is not reused.
 */
void bst_delete(int *ptr) {
    if (*ptr == -1) { return; }       // empty link: there is no node to remove
    if (nodes[*ptr].left == -1) {
        *ptr = nodes[*ptr].right;     // no left child: the right child, or -1, takes its place
        return;
    }
    if (nodes[*ptr].right == -1) {
        *ptr = nodes[*ptr].left;      // only a left child: it takes the node's place
        return;
    }
    int *next = &nodes[*ptr].right;   // the link that leads to the successor
    while (nodes[*next].left != -1) {
        next = &nodes[*next].left;
    }
    nodes[*ptr].data = nodes[*next].data;
    bst_delete(next);                 // the successor has at most one child
}
```
