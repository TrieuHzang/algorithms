/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
void backtrack(int* nums, int numsSize, int index,
               int* path, int pathSize,
               int** result, int* returnSize,
               int* columnSizes) {

    // Đã xét hết các phần tử
    if (index == numsSize) {
        result[*returnSize] = malloc(pathSize * sizeof(int));

        if (pathSize > 0) {
            memcpy(result[*returnSize], path,
                   pathSize * sizeof(int));
        }

        columnSizes[*returnSize] = pathSize;
        (*returnSize)++;
        return;
    }

    // Trường hợp 1: Không chọn nums[index]
    backtrack(nums, numsSize, index + 1,
              path, pathSize,
              result, returnSize, columnSizes);

    // Trường hợp 2: Chọn nums[index]
    path[pathSize] = nums[index];

    backtrack(nums, numsSize, index + 1,
              path, pathSize + 1,
              result, returnSize, columnSizes);
}

int** subsets(int* nums, int numsSize, int* returnSize,
              int** returnColumnSizes) {

    int total = 1 << numsSize;

    int** result = malloc(total * sizeof(int*));
    *returnColumnSizes = malloc(total * sizeof(int));

    int* path = malloc(numsSize * sizeof(int));

    *returnSize = 0;

    backtrack(nums, numsSize, 0, path, 0,
              result, returnSize, *returnColumnSizes);

    free(path);

    return result;
}