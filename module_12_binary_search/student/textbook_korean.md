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

root에서 시작해 노드마다 비교 결과에 따라 자식으로 내려간다. 탐색은 찾는 값이 있는 노드나 빈 자식 자리에서 끝난다. 빈 자식 자리에 이르면 다른 서브 트리는 앞선 비교에서 이미 모두 제외했으므로 찾는 값은 트리에 없다. 그 빈자리가 바로 찾던 값을 넣을 수 있는 유일한 자리다.

### 새 값은 어디에 넣을까?

먼저 넣으려는 값을 트리에서 찾는다. 각 값은 한 번만 저장하므로 같은 값이 이미 있으면 아무것도 추가하지 않는다. 찾지 못하면 빈 자식 자리에서 탐색이 끝나므로 그 자리에 새 값을 담은 노드를 연결한다.

### 모든 노드를 어떤 순서로 읽을까?

inorder 순회에서는 왼쪽 서브 트리, 현재 노드, 오른쪽 서브 트리 순으로 읽고, 각 서브 트리 안에서도 같은 순서를 따른다. 따라서 root의 값을 읽기 전에 그보다 작은 값을 모두 읽고, 그 뒤에 큰 값을 모두 읽는다. 모든 서브 트리에서도 같은 관계가 성립하므로 전체 값이 오름차순으로 나온다.

### 자식이 없거나 하나뿐인 노드를 어떻게 지울까?

지울 노드를 가리키던 연결이 그 자식을 가리키게 한다. 지울 노드가 리프라면 그 연결을 끊는다. 자식이 한 단계 올라가도 그 자식과 그 아래의 값들은 위쪽의 각 노드를 기준으로 원래 있던 쪽에 남으므로 트리의 순서가 유지된다. root에도 같은 규칙을 적용한다. 자식이 하나면 그 자식이 새 root가 되고, 하나뿐인 노드를 지우면 트리가 빈다.

### 자식이 둘인 노드의 값은 무엇으로 바꿀까?

대신 넣을 값은 왼쪽 서브 트리의 모든 값보다 크고, 오른쪽 서브 트리에 남을 어느 값보다도 작아야 한다. 오른쪽 서브 트리의 가장 작은 값이 이 조건을 만족한다. 그 서브 트리의 root에서 왼쪽 자식만 따라가면 그 값이 있는 노드에서 멈춘다. 이 노드가 지울 노드의 inorder 후속 노드다. 그 값을 지울 노드에 복사한 다음, 값을 가져온 노드를 원래 자리에서 지운다. 후속 노드는 오른쪽 서브 트리에서 가장 작은 값을 가지므로 왼쪽 자식이 없다. 오른쪽 자식은 있을 수 있으므로 자식이 없거나 하나일 때의 규칙으로 지운다.

## 효율 계산해 보기

### 배열에서 값을 찾을 때 몇 번 비교할까?

찾는 값과 비교한 횟수로 탐색에 든 일을 잴 수 있다. 값이 n개인 배열을 한 칸씩 확인하면 최대 n번 비교한다. 찾는 값이 마지막 칸에 있거나 배열에 없으면 n번 모두 비교해야 한다. 정렬된 배열에서는 가운데 값과 한 번 비교할 때마다 남는 범위가 절반 이하로 줄어든다. k번 비교한 뒤에 남는 값은 최대 n/2ᵏ개다. 2ᵏ이 n보다 커지면 한 개도 남지 않으므로 약 log₂ n번이면 탐색이 끝난다.

### 트리에서 탐색 경로의 길이는 무엇에 따라 달라질까?

트리에서는 탐색 경로에 있는 노드마다 한 번씩 비교한다. root에서 가장 먼 리프까지 연결이 h개이면 그 경로의 노드는 h + 1개다. 따라서 높이가 h인 트리에서 가장 긴 탐색은 h + 1번 비교한다. 정렬된 배열에서 가운데 값을 골라 만든 균형 트리는 한 층 내려갈 때마다 남는 값의 수가 절반 이하로 줄어든다. 따라서 높이는 약 log₂ n이고, 탐색에 필요한 비교 횟수도 배열의 이진 탐색과 비슷하다. 빈 트리에 값을 오름차순으로 하나씩 넣으면 새 값은 매번 바로 전에 넣은 노드의 오른쪽 자식이 된다. 이렇게 노드가 한 줄로 이어지면 값을 하나씩 확인할 때처럼 최대 n번 비교해야 한다.

### 새 값을 넣는 데 얼마나 많은 일이 필요할까?

배열과 트리 모두 먼저 새 값이 들어갈 자리를 찾는다. 정렬된 배열에서는 그 자리를 빨리 찾아도 새 값보다 큰 값을 모두 한 칸씩 뒤로 옮겨야 한다. 값이 n개면 최대 n개를 옮긴다. 트리에서는 자리를 찾은 뒤 자식 연결 하나만 바꾸면 된다. 따라서 새 값을 넣는 비용은 자리를 찾는 탐색에 달려 있고, 트리가 균형을 유지하면 비교 횟수는 약 log₂ n이다. 지우는 비용도 넣는 비용과 같다. 탐색으로 지울 자리를 찾은 뒤 연결 하나를 바꾼다. 값을 넣거나 지울 때도 트리의 균형을 유지하려면 별도의 규칙이 필요하다. 그 규칙은 이 장에서 다루지 않는다.

### 트리를 만드는 데 필요한 일과 공간은 얼마나 될까?

정렬된 배열로 균형 트리를 만들 때 범위를 나누는 동안 각 값은 정확히 한 번 가운데 값으로 선택된다. 그 값으로 노드를 만들고 왼쪽과 오른쪽 서브 트리를 연결하는 데 드는 일은 일정하다. 따라서 값이 n개면 전체 작업은 약 n단계로 끝난다. 배열이 이미 정렬되어 있어 가운데 위치만 찾으면 되므로 값끼리 비교할 필요도 없다. 트리에는 값마다 노드가 하나씩 필요하다. 배열은 한 칸에 값 하나를 저장하지만, 트리의 노드는 값 하나와 두 자식의 인덱스까지 세 값을 저장한다.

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

### 빈 자식 연결

어떤 노드도 가리키지 않는 자식 연결이다. 없는 값을 찾는 탐색은 이 자리에서 끝나고, 새 값을 넣을 때는 여기에 새 노드를 연결한다.

### inorder

왼쪽 서브 트리, 현재 노드, 오른쪽 서브 트리 순으로 방문하는 방법이다.

### inorder 후속 노드

inorder에서 현재 노드 바로 다음에 방문하는 노드다. 오른쪽 서브 트리가 있으면 그 서브 트리의 가장 왼쪽 노드가 후속 노드다.

### 노드 풀

모든 노드를 저장하는 배열 `nodes`다.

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

노드 풀의 첫 칸부터 첫 빈칸 바로 앞까지는 이미 배정된 슬롯이다. root와 자식 연결에는 배정된 슬롯의 인덱스 또는 빈자리를 뜻하는 `-1`이 들어간다. 서브 트리를 만들 때는 두 자식의 인덱스를 먼저 구한 뒤 부모의 슬롯을 배정한다. 새 리프를 넣을 때는 첫 빈칸을 쓰므로 기존 노드의 인덱스가 유지된다. 노드를 지울 때는 연결 하나만 바꾸고 슬롯은 반납하지 않는다. 따라서 어느 연결도 가리키지 않는 슬롯이 배정된 채로 남을 수 있다. 풀을 초기화하면 기존 트리는 모두 사라진다.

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

root 인덱스에서 시작해 현재 노드의 인덱스를 기억한다. 노드를 읽기 전에 인덱스가 빈 연결을 뜻하는 `-1`인지 확인한다. 빈 연결이면 `-1`을 반환한다. 노드의 값이 찾는 값과 같으면 현재 인덱스를 반환하고, 다르면 비교 결과에 따라 왼쪽이나 오른쪽 자식의 인덱스로 바꾼다.

### 새 값을 넣을 때 어느 연결을 기억할까?

탐색할 때처럼 내려가되, 자식으로 이동하기 전에 따라갈 자식 연결의 주소를 기억한다. 이미 있는 값을 만나면 풀이 가득 차 있어도 그 노드의 인덱스를 반환한다. 없는 값을 넣으려면 빈 슬롯이 하나 필요하다. 새 노드를 배정하면 기억해 둔 주소에 그 인덱스를 써서 탐색이 끝난 빈 연결이 새 노드를 가리키게 한다. 배정에 실패하면 연결은 빈 채로 남고 호출은 `-1`을 반환한다. 빈 트리에서는 따라온 자식 연결이 없으므로 호출한 쪽에서 첫 삽입에 성공했을 때 반환된 인덱스를 root로 보관한다. 이후 삽입에 성공하면 넣으려던 값이 있는 노드의 인덱스가 반환되므로 그 값으로 root를 바꾸지 않는다.

### 모든 노드를 어떻게 순서대로 방문할까?

서브 트리의 root 인덱스를 받아 시작한다. 빈 연결을 뜻하는 `-1`이면 즉시 호출을 끝낸다. 그렇지 않으면 왼쪽 자식의 인덱스로 같은 함수를 호출한 뒤 현재 노드의 값을 읽고, 오른쪽 자식의 인덱스로 같은 함수를 호출한다. 실습 코드에서는 값을 읽는 데까지만 구현한다. 읽은 값을 어떻게 처리할지는 정해 두지 않았다.

### 노드를 가리키는 연결로 그 노드를 어떻게 지울까?

지울 노드를 가리키는 연결의 주소를 받는다. root를 지울 때는 root 인덱스를 담은 변수의 주소이고, 자식을 지울 때는 부모의 왼쪽이나 오른쪽 자식 필드의 주소다. 연결이 비어 있으면 지울 노드가 없다. 자식이 하나면 그 주소에 자식의 인덱스를 쓰고, 자식이 없으면 `-1`을 쓴다. 자식이 둘이면 오른쪽 연결을 한 번 따라간 뒤 왼쪽 자식이 없는 노드에 이를 때까지 왼쪽으로 내려간다. 이때도 연결을 따라갈 때마다 그 주소를 기억한다. 이렇게 찾은 후속 노드의 값을 원래 지우려던 노드에 복사한 뒤, 마지막으로 기억한 주소를 통해 후속 노드를 지운다. 후속 노드는 자식이 많아야 하나이므로 앞에서 본 규칙을 그대로 쓴다. 지운 노드의 슬롯은 풀에 반납하지 않는다.

## 새로운 C 문법 설명

### 정수 나눗셈은 어느 가운데 칸을 고를까?

범위가 비어 있지 않으면 `(low + high) / 2`의 두 인덱스는 모두 0 이상이다. 정수 나눗셈은 소수 부분을 버리므로 여기서는 나눈 값을 내림한 인덱스를 얻는다. 칸 수가 홀수면 정확히 가운데 칸이고, 짝수면 가운데 두 칸 중 앞 칸이다.

### 증가하기 전의 개수가 왜 새 노드의 인덱스일까?

`nodes_size++`처럼 변수 이름 뒤에 `++`를 쓰면 식의 값은 변수가 증가하기 전의 값이다. 슬롯 번호는 `0`부터 시작하므로 지금까지 배정한 슬롯의 개수가 곧 첫 빈칸의 인덱스다. 그 칸을 배정하고 나면 하나 늘어난 `nodes_size`가 다시 다음 빈칸의 인덱스가 된다.

### 자식 연결을 읽으면 다음 위치를 어떻게 알 수 있을까?

`nodes[i].right`는 슬롯 `i`에 있는 노드의 `right` 필드를 읽는다. 이 필드에는 오른쪽 자식이 있는 슬롯의 인덱스가 들어 있다. 그 값을 `i`에 대입하면 탐색 위치가 오른쪽 자식으로 옮겨진다. 왼쪽 자식도 같은 방법으로 따라간다. 반복문은 다음 노드를 읽기 전에 새 인덱스가 `-1`인지 확인한다.

### 변수에 연결의 주소를 어떻게 기억할까?

`&nodes[i].left`는 슬롯 `i`에 있는 노드의 왼쪽 자식 필드의 주소다. `ptr`처럼 `int *` 형식으로 선언한 변수에 이 주소를 저장하면 `*ptr`는 그 필드 자체를 뜻한다. 따라서 `*ptr`의 값은 자식 인덱스이고, `*ptr`에 새 인덱스를 대입하면 풀에 저장된 자식 연결이 바뀐다. `NULL`은 포인터가 아무 곳도 가리키지 않을 때의 값이다. root 인덱스를 담은 변수의 주소인 `&root`도 같은 방식으로 쓸 수 있어 삭제 함수 안에서 root를 바꿀 수 있다.

### `value`를 왜 `void`로 형 변환할까?

`inorder_traversal`은 노드에서 읽은 값을 `value`에 담는다. `(void)value;`는 `value`를 읽고 그 결과를 버린다. 이렇게 쓰면 읽은 값을 더 사용하지 않는 것이 의도된 동작임을 컴파일러에 알릴 수 있다.

## C 구현

### 배열에 저장된 데이터

```c
#include <stdlib.h>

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
 * Search the BST whose root is node i for val.
 * Smaller values are in the left subtree and larger values in the right,
 * so each comparison moves one level down the tree.
 * Returns the index of the node holding val, or -1 if it is not there.
 */
int bst_search(int i, int val) {
    while (i != -1) {                 // stop after stepping onto an empty link
        if (val == nodes[i].data) {
            return i;
        } else if (val < nodes[i].data) {
            i = nodes[i].left;
        } else {
            i = nodes[i].right;
        }
    }
    return -1;
}
```

### 이진 탐색 트리에 값 넣기

```c
/*
 * Insert val into the BST whose root is node i.
 * Returns the index of the node holding val:
 *   - the existing node, if val is already in the tree (nothing is added)
 *   - the new node, otherwise
 *   - -1, if the node pool is full
 * If the tree is empty (i == -1), the new node is the root, so the caller
 * must keep the returned index as the root.
 */
int bst_add(int i, int val) {
    int *ptr = NULL;                  // the link that led to node i; NULL while i is the root
    while (i != -1) {                 // walk down exactly as bst_search does
        if (val == nodes[i].data) {
            return i;                 // duplicate: do not insert it again
        }
        if (val < nodes[i].data) {
            ptr = &nodes[i].left;
        } else {
            ptr = &nodes[i].right;
        }
        i = *ptr;
    }
    // i == -1 here: *ptr is the empty link where val belongs.
    // Allocating only now means a duplicate never uses up a slot.
    int node = new_node(val, -1, -1);
    if (ptr != NULL) {                // ptr == NULL means the tree was empty
        *ptr = node;                  // if the pool is full, node is -1 and the link stays -1
    }
    return node;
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
    int i = *ptr;
    if (i == -1) { return; }          // empty link: there is no node to remove
    int l = nodes[i].left;
    int r = nodes[i].right;
    if (l == -1 || r == -1) {
        if (l == -1) {
            *ptr = r;                 // no left child: the right child, or -1, takes its place
        } else {
            *ptr = l;                 // only a left child: it takes the node's place
        }
        return;
    }
    int *next = &nodes[i].right;      // the link that leads to the successor
    while (nodes[*next].left != -1) {
        next = &nodes[*next].left;
    }
    nodes[i].data = nodes[*next].data;
    bst_delete(next);                 // the successor has at most one child
}
```
