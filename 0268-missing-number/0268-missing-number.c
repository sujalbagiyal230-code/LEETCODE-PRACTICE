int missingNumber(int* nums, int numsSize) {
    long total = (long)numsSize * (numsSize + 1) / 2;
    long actual = 0;

    for (int i = 0; i < numsSize; i++) {
        actual += nums[i];
    }

    return (int)(total - actual);
}