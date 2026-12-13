/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
void backtrack(int* nums, int n, int depth,
               int* path, bool* used,
               int** result, int* returnSize) {

    // Đã tạo được một hoán vị hoàn chỉnh
    if (depth == n) {
        result[*returnSize] = malloc(n * sizeof(int));

        memcpy(result[*returnSize], path,
               n * sizeof(int));

        (*returnSize)++;
        return;
    }

    for (int i = 0; i < n; i++) {
        if (used[i])
            continue;

        // Chọn phần tử
        path[depth] = nums[i];
        used[i] = true;

        // Đệ quy
        backtrack(nums, n, depth + 1, path,
                  used, result, returnSize);

        // Quay lui
        used[i] = false;
    }
}

int** permute(int* nums, int numsSize,
              int* returnSize,
              int** returnColumnSizes) {

    int total = 1;

    // Tính n!
    for (int i = 1; i <= numsSize; i++)
        total *= i;

    int** result = malloc(total * sizeof(int*));

    *returnColumnSizes = malloc(total * sizeof(int));

    int* path = malloc(numsSize * sizeof(int));
    bool* used = calloc(numsSize, sizeof(bool));

    *returnSize = 0;

    backtrack(nums, numsSize, 0, path,
              used, result, returnSize);

    for (int i = 0; i < *returnSize; i++)
        (*returnColumnSizes)[i] = numsSize;

    free(path);
    free(used);

    return result;
}