//1.移除元素
//给你一个数组 nums 和一个值 val，你需要 原地 移除所有数值等于 val 的元素。元素的顺序可能发生改变。然后返回 nums 中与 val 不同的元素的数量。
//
//假设 nums 中不等于 val 的元素数量为 k，要通过此题，您需要执行以下操作：
//
//更改 nums 数组，使 nums 的前 k 个元素包含不等于 val 的元素。nums 的其余元素和 nums 的大小并不重要。
//返回 k。

int removeElement(int* nums, int numsSize, int val) {
    //创建两个变量
    int src = 0, dst = 0;
    while (src < numsSize)
    {
        //src的值为val，src++
        //src的值不为val，赋值再整体++
        if (nums[src] != val)
        {
            nums[dst] = nums[src];
            dst++;
        }
        src++;
    }
    return dst;
}


//2.删除排序数组中的重复项
//给你一个 非严格递增排列 的数组 nums ，请你 原地 删除重复出现的元素，使每个元素 只出现一次 ，返回删除后数组的新长度。元素的 相对顺序 应该保持 一致 。然后返回 nums 中唯一元素的个数。
//
//考虑 nums 的唯一元素的数量为 k ，你需要做以下事情确保你的题解可以被通过：
//
//更改数组 nums ，使 nums 的前 k 个元素包含唯一元素，并按照它们最初在 nums 中出现的顺序排列。nums 的其余元素与 nums 的大小不重要。
//返回 k 。

int removeDuplicates(int* nums, int numsSize) {
    //创建两个变量
    int dst = 0, src = dst + 1;
    while (src < numsSize)
    {
        //src和dst的值相等，src++
        //src和dst的值不相等，dst++，赋值，src++
        if (nums[src] != nums[dst] && ++dst != src)
        {
            nums[dst] = nums[src];
        }
        src++;
    }
    return dst + 1;
}


//3.合并两个有序数组
//给你两个按 非递减顺序 排列的整数数组 nums1 和 nums2，另有两个整数 m 和 n ，分别表示 nums1 和 nums2 中的元素数目。
//
//请你 合并 nums2 到 nums1 中，使合并后的数组同样按 非递减顺序 排列。
//
//注意：最终，合并后数组不应由函数返回，而是存储在数组 nums1 中。为了应对这种情况，nums1 的初始长度为 m + n，其中前 m 个元素表示应合并的元素，后 n 个元素为 0 ，应忽略。nums2 的长度为 n 。
void merge(int* nums1, int nums1Size, int m, int* nums2, int nums2Size, int n) {
    int l1 = m - 1;
    int l2 = n - 1;
    int l3 = m + n - 1;

    while (l1 >= 0 && l2 >= 0)
    {
        //比较谁大，谁先往后撤
        if (nums1[l1] > nums2[l2])
        {
            nums1[l3--] = nums1[l1--];
        }
        else
        {
            nums1[l3--] = nums2[l2--];
        }
    }
    //l1越界（l2没有越界，需要特殊处理）
    while (l2 >= 0)
    {
        nums1[l3--] = nums2[l2--];
    }
    //l2越界（不需要处理）
    //l1、l2同时越界（不会存在）
}




#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 方法一：快慢指针
int removeElement1(int* nums, int numsSize, int val) {
    int slow = 0;
    for (int fast = 0; fast < numsSize; fast++) {
        if (nums[fast] != val) {
            nums[slow] = nums[fast];
            slow++;
        }
    }
    return slow;
}

// 方法二：双指针优化
int removeElement2(int* nums, int numsSize, int val) {
    int left = 0;
    int right = numsSize - 1;

    while (left <= right) {
        if (nums[left] == val) {
            nums[left] = nums[right];
            right--;
        }
        else {
            left++;
        }
    }

    return left;
}

// 生成随机测试数组
void generateTestArray(int* nums, int size, float removeRatio) {
    srand(time(NULL));
    int removeCount = size * removeRatio;

    for (int i = 0; i < size; i++) {
        if (i < removeCount) {
            nums[i] = 999; // 要移除的值
        }
        else {
            nums[i] = rand() % 100; // 随机保留的值
        }
    }

    // 打乱数组顺序
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = nums[i];
        nums[i] = nums[j];
        nums[j] = temp;
    }
}

// 复制数组
void copyArray(int* src, int* dest, int size) {
    for (int i = 0; i < size; i++) {
        dest[i] = src[i];
    }
}

// 性能测试函数
void performanceTest(int arraySize, float removeRatio, int iterations) {
    printf("测试配置: 数组大小=%d, 移除比例=%.1f%%, 迭代次数=%d\n",
        arraySize, removeRatio * 100, iterations);

    // 分配内存
    int* original = (int*)malloc(arraySize * sizeof(int));
    int* test1 = (int*)malloc(arraySize * sizeof(int));
    int* test2 = (int*)malloc(arraySize * sizeof(int));

    // 生成测试数据
    generateTestArray(original, arraySize, removeRatio);

    clock_t start, end;
    double time1 = 0, time2 = 0;
    int result1, result2;

    // 多次测试取平均值
    for (int i = 0; i < iterations; i++) {
        copyArray(original, test1, arraySize);
        copyArray(original, test2, arraySize);

        // 测试方法一
        start = clock();
        result1 = removeElement1(test1, arraySize, 999);
        end = clock();
        time1 += ((double)(end - start)) / CLOCKS_PER_SEC;

        // 测试方法二
        start = clock();
        result2 = removeElement2(test2, arraySize, 999);
        end = clock();
        time2 += ((double)(end - start)) / CLOCKS_PER_SEC;
    }

    // 计算平均时间（毫秒）
    double avgTime1 = (time1 * 1000) / iterations;
    double avgTime2 = (time2 * 1000) / iterations;

    printf("方法一(快慢指针): %.4f ms\n", avgTime1);
    printf("方法二(双指针优化): %.4f ms\n", avgTime2);
    printf("性能差异: %.2f%%\n", ((avgTime2 - avgTime1) / avgTime1) * 100);

    if (avgTime1 < avgTime2) {
        printf("方法一更快，快 %.2f%%\n", ((avgTime2 - avgTime1) / avgTime1) * 100);
    }
    else {
        printf("方法二更快，快 %.2f%%\n", ((avgTime1 - avgTime2) / avgTime2) * 100);
    }
    printf("结果验证: %s\n\n", (result1 == result2) ? "✓ 通过" : "✗ 失败");

    free(original);
    free(test1);
    free(test2);
}

// 详细测试单个场景
void detailedTest(int arraySize, float removeRatio) {
    printf("=== 详细测试: 数组大小=%d, 移除比例=%.1f%% ===\n", arraySize, removeRatio * 100);

    int* nums = (int*)malloc(arraySize * sizeof(int));
    generateTestArray(nums, arraySize, removeRatio);

    int* copy1 = (int*)malloc(arraySize * sizeof(int));
    int* copy2 = (int*)malloc(arraySize * sizeof(int));
    copyArray(nums, copy1, arraySize);
    copyArray(nums, copy2, arraySize);

    clock_t start, end;

    // 测试方法一
    start = clock();
    int result1 = removeElement1(copy1, arraySize, 999);
    end = clock();
    double time1 = ((double)(end - start)) * 1000 / CLOCKS_PER_SEC;

    // 测试方法二
    start = clock();
    int result2 = removeElement2(copy2, arraySize, 999);
    end = clock();
    double time2 = ((double)(end - start)) * 1000 / CLOCKS_PER_SEC;

    printf("方法一: %.4f ms, 结果长度: %d\n", time1, result1);
    printf("方法二: %.4f ms, 结果长度: %d\n", time2, result2);
    printf("时间差: %.4f ms\n", time2 - time1);

    if (time1 < time2) {
        printf("方法一更快，快 %.2f%%\n", ((time2 - time1) / time1) * 100);
    }
    else {
        printf("方法二更快，快 %.2f%%\n", ((time1 - time2) / time2) * 100);
    }
    printf("结果验证: %s\n\n", (result1 == result2) ? "✓ 通过" : "✗ 失败");

    free(nums);
    free(copy1);
    free(copy2);
}

int main() {
    printf("=== 移除元素算法性能对比测试 ===\n\n");

    // 测试不同场景
    printf("1. 要移除的元素很少 (10%%)\n");
    performanceTest(100000, 0.1, 100);

    printf("2. 要移除的元素适中 (50%%)\n");
    performanceTest(100000, 0.5, 100);

    printf("3. 要移除的元素很多 (90%%)\n");
    performanceTest(100000, 0.9, 100);

    printf("4. 所有元素都要移除 (100%%)\n");
    performanceTest(100000, 1.0, 100);

    printf("5. 没有元素要移除 (0%%)\n");
    performanceTest(100000, 0.0, 100);

    // 详细测试一些边界情况
    printf("=== 边界情况详细测试 ===\n");
    detailedTest(1000, 0.01);   // 很少要移除的元素
    detailedTest(1000, 0.99);   // 很多要移除的元素

    return 0;
}