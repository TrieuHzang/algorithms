/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

long long* solve(char* expression, int left, int right,
                 int* size) {
    long long* result = NULL;
    *size = 0;

    for (int i = left; i <= right; i++) {
        char op = expression[i];

        if (op == '+' || op == '-' || op == '*') {
            int leftSize, rightSize;

            long long* L = solve(expression, left,
                                 i - 1, &leftSize);

            long long* R = solve(expression, i + 1,
                                 right, &rightSize);

            result = realloc(result,
                (*size + leftSize * rightSize)
                * sizeof(long long));

            for (int j = 0; j < leftSize; j++) {
                for (int k = 0; k < rightSize; k++) {
                    long long value;

                    if (op == '+')
                        value = L[j] + R[k];
                    else if (op == '-')
                        value = L[j] - R[k];
                    else
                        value = L[j] * R[k];

                    result[(*size)++] = value;
                }
            }

            free(L);
            free(R);
        }
    }

    // Trường hợp cơ sở: biểu thức chỉ chứa số
    if (*size == 0) {
        long long num = 0;

        for (int i = left; i <= right; i++) {
            num = num * 10 + expression[i] - '0';
        }

        result = malloc(sizeof(long long));
        result[0] = num;
        *size = 1;
    }

    return result;
}

int* diffWaysToCompute(char* expression, int* returnSize) {
    long long* temp = solve(expression, 0,
                            strlen(expression) - 1,
                            returnSize);

    int* result = malloc(*returnSize * sizeof(int));

    for (int i = 0; i < *returnSize; i++) {
        result[i] = (int)temp[i];
    }

    free(temp);
    return result;
}