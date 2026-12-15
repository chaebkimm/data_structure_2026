int main(void) {
    int array[10] = {
        100, 200, 300, 400, 500,
        0, 0, 0, 0, 0
    };
    int capacity = 10;
    int size = 5;

    int pos = 1;
    if (pos >= 0 && pos < size) {
        int data = array[pos];
        array[pos] = 500;
    }

    int target = 300;
    int i;
    for (i = 0; i < size; i += 1) {
        if (array[i] == target) {
            break;
        }
    }

    if (pos >= 0 && pos < size) {
        for (i = pos + 1; i < size; i += 1) {
            array[i - 1] = array[i];
        }
        size = size - 1;
    }

    if (pos >= 0 && pos <= size && size < capacity) {
        for (i = size - 1; i >= pos; i -= 1) {
            array[i + 1] = array[i];
        }
        array[pos] = 600;
        size = size + 1;
    }

    char eq[10] = "1+2-3";
    int eq_capacity = 10;
    int eq_size = 5;

    i = 0;
    int result = eq[i++] - '0';
    while (i < eq_size) {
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
}
