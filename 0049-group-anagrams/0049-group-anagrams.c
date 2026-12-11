/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
typedef struct {
    int count[26];
    int groupId;
} HashEntry;

char*** groupAnagrams(char** strs, int strsSize,
                      int* returnSize,
                      int** returnColumnSizes) {
    int capacity = strsSize * 2 + 1;

    HashEntry* table = calloc(capacity, sizeof(HashEntry));

    char*** result = malloc(strsSize * sizeof(char**));
    int* sizes = calloc(strsSize, sizeof(int));
    int* groupOf = malloc(strsSize * sizeof(int));

    *returnSize = 0;

    for (int i = 0; i < strsSize; i++) {
        int count[26] = {0};

        // Đếm tần suất ký tự
        for (int j = 0; strs[i][j] != '\0'; j++) {
            count[strs[i][j] - 'a']++;
        }

        // Tính giá trị hash
        unsigned long long hash = 0;

        for (int j = 0; j < 26; j++) {
            hash = hash * 131 + count[j];
        }

        int index = hash % capacity;

        // Xử lý va chạm bằng Linear Probing
        while (table[index].groupId != 0 &&
               memcmp(table[index].count,
                      count, sizeof(count)) != 0) {
            index = (index + 1) % capacity;
        }

        // Tạo nhóm mới nếu chưa tồn tại
        if (table[index].groupId == 0) {
            memcpy(table[index].count, count, sizeof(count));
            table[index].groupId = ++(*returnSize);
        }

        int group = table[index].groupId - 1;

        groupOf[i] = group;
        sizes[group]++;
    }

    // Cấp phát bộ nhớ cho từng nhóm
    for (int i = 0; i < *returnSize; i++) {
        result[i] = malloc(sizes[i] * sizeof(char*));
        sizes[i] = 0;
    }

    // Đưa các chuỗi vào nhóm tương ứng
    for (int i = 0; i < strsSize; i++) {
        int group = groupOf[i];
        result[group][sizes[group]++] = strs[i];
    }

    *returnColumnSizes = sizes;

    free(table);
    free(groupOf);

    return result;
}