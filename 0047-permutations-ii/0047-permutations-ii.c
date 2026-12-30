/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int compare(const void* a, const void* b) {
    return *(const int*)a - *(const int*)b;
}

void backtrack(int* nums, int n, int* path, int* used,
               int depth, int** result, int* returnSize,
               int* columnSizes) {

    if (depth == n) {
        result[*returnSize] = malloc(n * sizeof(int));

        for (int i = 0; i < n; i++) {
            result[*returnSize][i] = path[i];
        }

        columnSizes[*returnSize] = n;
        (*returnSize)++;
        return;
    }

    for (int i = 0; i < n; i++) {
        if (used[i])
            continue;

        // Bỏ qua phần tử trùng lặp
        if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1])
            continue;

        path[depth] = nums[i];
        used[i] = 1;

        backtrack(nums, n, path, used, depth + 1,
                  result, returnSize, columnSizes);

        used[i] = 0;
    }
}

int** permuteUnique(int* nums, int numsSize, int* returnSize,
                    int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), compare);

    int capacity = 1;

    for (int i = 2; i <= numsSize; i++)
        capacity *= i;

    int** result = malloc(capacity * sizeof(int*));
    *returnColumnSizes = malloc(capacity * sizeof(int));
    *returnSize = 0;

    int path[8];
    int used[8] = {0};

    backtrack(nums, numsSize, path, used, 0,
              result, returnSize, *returnColumnSizes);

    return result;
}