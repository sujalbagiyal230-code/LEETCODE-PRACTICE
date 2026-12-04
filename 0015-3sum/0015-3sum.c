#include <stdlib.h>

static int cmp_ints(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (numsSize < 3) {
        return NULL;
    }

    qsort(nums, (size_t)numsSize, sizeof(int), cmp_ints);

    int cap = 16;
    int** ans = (int**)malloc((size_t)cap * sizeof(int*));
    int* cols = (int*)malloc((size_t)cap * sizeof(int));

    for (int i = 0; i < numsSize - 2; i++) {
        if (nums[i] > 0) {
            break;
        }
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int lo = i + 1;
        int hi = numsSize - 1;

        while (lo < hi) {
            long sum = (long)nums[i] + nums[lo] + nums[hi];
            if (sum == 0) {
                if (*returnSize == cap) {
                    cap *= 2;
                    ans = (int**)realloc(ans, (size_t)cap * sizeof(int*));
                    cols = (int*)realloc(cols, (size_t)cap * sizeof(int));
                }

                int* triplet = (int*)malloc(3 * sizeof(int));
                triplet[0] = nums[i];
                triplet[1] = nums[lo];
                triplet[2] = nums[hi];

                ans[*returnSize] = triplet;
                cols[*returnSize] = 3;
                (*returnSize)++;

                lo++;
                hi--;

                while (lo < hi && nums[lo] == nums[lo - 1]) {
                    lo++;
                }
                while (lo < hi && nums[hi] == nums[hi + 1]) {
                    hi--;
                }
            } else if (sum < 0) {
                lo++;
            } else {
                hi--;
            }
        }
    }

    *returnColumnSizes = cols;
    return ans;
}