/*
 * 35. 搜索插入位置  https://leetcode.cn/problems/search-insert-position/
 * 章节：01 数组（704 二分查找的相关题）｜ 状态：✅ 独立做出（2026-12-01）
 *
 * 题意：升序、无重复数组 nums 中找 target，存在返回下标；
 *       不存在返回它按顺序插入的位置。要求 O(log n)。
 *
 * 思路：
 *   暴力：从头遍历，找到第一个 nums[i] >= target 的 i，找不到返回 n。O(n)。
 *   优化：二分查找（左闭右闭 [left, right]）。和 704 唯一的区别是找不到时的返回值。
 *
 *   插入位置一共四种情况：
 *     1. target 在所有元素之前        -> 0
 *     2. target 等于某个元素          -> 该元素下标（循环里直接 return mid）
 *     3. target 插在两个元素之间      -> 第一个比它大的元素的下标
 *     4. target 在所有元素之后        -> n
 *
 *   为什么最后返回 right + 1：
 *     循环中始终保持：下标 < left 的元素都 < target，下标 > right 的元素都 > target。
 *     循环结束时 left == right + 1，所以 right + 1（也就是 left）
 *     恰好是第一个 > target 的位置，即插入位置。四种情况全部被覆盖：
 *       情况 1：right 一路左移到 -1，返回 0
 *       情况 4：left 一路右移到 n，right = n - 1，返回 n
 *
 * 复杂度：时间 O(log n)，空间 O(1)
 *
 * 易错点：
 *   1. 返回 right + 1 或 left 都对，但不能返回 right 或 mid
 *   2. 左闭右开写法 [left, right) 中，结束时 left == right，返回 right（或 left）
 *   3. mid = left + (right - left) / 2 防溢出
 *
 * 输入格式（可连续多组，读到 EOF 结束）：
 *   第一行：n
 *   第二行：n 个整数 nums
 *   第三行：target
 * 输出：每组一行，插入位置
 *
 * 样例输入：
 *   4
 *   1 3 5 6
 *   5
 *   4
 *   1 3 5 6
 *   2
 * 样例输出：
 *   2
 *   1
 *
 * 编译运行：g++ -std=c++17 -O2 -Wall 0035_search_insert_position.cpp -o run
 *   ./run < input.txt     按输入格式读数据
 *   ./run test            跑内置测试（含边界情况）
 */
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 写法一：左闭右闭 [left, right]（我的写法）
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size() - 1;

        while (left <= right) {
            int mid = left + ((right - left) / 2);
            if (target < nums[mid]) {
                right = mid - 1;
            } else if (target > nums[mid]) {
                left = mid + 1;
            } else {
                return mid;                   // 情况 2：找到
            }
        }
        return right + 1;                     // 此时 left == right + 1，即插入位置
    }
};

// 写法二：左闭右开 [left, right)（对照用）
class Solution2 {
public:
    int searchInsert(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size();

        while (left < right) {
            int mid = left + ((right - left) / 2);
            if (nums[mid] == target) return mid;
            if (nums[mid] < target) left = mid + 1;
            else right = mid;
        }
        return right;                         // 此时 left == right
    }
};

static int runTests() {
    struct Case { vector<int> nums; int target; int expected; string name; };
    vector<Case> cases = {
        {{1, 3, 5, 6}, 5, 2, "示例1：存在"},
        {{1, 3, 5, 6}, 2, 1, "示例2：插在中间"},
        {{1, 3, 5, 6}, 7, 4, "示例3：插在最后"},
        {{1, 3, 5, 6}, 0, 0, "示例4：插在最前"},
        {{1}, 1, 0, "单元素：命中"},
        {{1}, 0, 0, "单元素：插前面"},
        {{1}, 2, 1, "单元素：插后面"},
        {{1, 3}, 2, 1, "两元素：插中间"},
        {{-10000, 10000}, 0, 1, "取值边界"},
    };

    Solution s1;
    Solution2 s2;
    int failed = 0;
    for (auto& c : cases) {
        int r1 = s1.searchInsert(c.nums, c.target);
        int r2 = s2.searchInsert(c.nums, c.target);
        bool ok = (r1 == c.expected && r2 == c.expected);
        if (!ok) ++failed;
        cout << (ok ? "[PASS] " : "[FAIL] ") << c.name
             << "  期望=" << c.expected << " 闭区间=" << r1 << " 左闭右开=" << r2 << '\n';
    }
    cout << (failed == 0 ? "全部通过" : "有失败用例：" + to_string(failed)) << '\n';
    return failed == 0 ? 0 : 1;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "test") {
        return runTests();
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    Solution sol;
    while (cin >> n) {
        vector<int> nums(n);
        for (int i = 0; i < n; ++i) cin >> nums[i];
        int target;
        cin >> target;
        cout << sol.searchInsert(nums, target) << '\n';
    }
    return 0;
}
