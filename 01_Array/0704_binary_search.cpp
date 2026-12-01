/*
 * 704. 二分查找  https://leetcode.cn/problems/binary-search/
 * 章节：01 数组 ｜ 状态：✅ 独立做出（2026-11-30）
 *
 * 题意：升序、无重复的整型数组 nums 中查找 target，存在返回下标，否则返回 -1。
 *
 * 思路：
 *   暴力：从头到尾遍历，O(n)。
 *   优化：二分查找。数组有序，每次用 nums[mid] 与 target 比较即可排除一半区间。
 *   关键是“循环不变量”——先定好区间含义，再让 while 条件和边界更新都服从它。
 *
 *   写法一 左闭右闭 [left, right]（我的写法）
 *     right = n - 1；while (left <= right)；nums[mid] > target 时 right = mid - 1
 *   写法二 左闭右开 [left, right)
 *     right = n；    while (left <  right)；nums[mid] > target 时 right = mid
 *
 * 复杂度：时间 O(log n)，空间 O(1)
 *
 * 易错点：
 *   1. mid 写成 left + (right - left) / 2，防止 left + right 溢出
 *   2. 两种写法的 right 初值 / while 条件 / right 更新 必须整套一致，不能混用
 *   3. 闭区间里 left == right 时区间仍有一个元素，所以是 <=，否则会漏掉最后一个元素
 *   4. 若 target 不存在，循环结束时 left 恰好是插入位置（35 题会用到）
 *
 * 输入格式（可连续多组，读到 EOF 结束）：
 *   第一行：n
 *   第二行：n 个整数 nums
 *   第三行：target
 * 输出：每组一行，target 的下标或 -1
 *
 * 样例输入：
 *   6
 *   -1 0 3 5 9 12
 *   9
 *   6
 *   -1 0 3 5 9 12
 *   2
 * 样例输出：
 *   4
 *   -1
 *
 * 编译运行：g++ -std=c++17 -O2 -Wall 0704_binary_search.cpp -o run
 *   ./run < input.txt     按输入格式读数据
 *   ./run test            跑内置测试（含边界情况）
 */
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 写法一：左闭右闭 [left, right]
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size() - 1;          // right 是合法下标

        while (left <= right) {               // [left, left] 仍有一个元素
            int mid = left + ((right - left) / 2);
            if (nums[mid] < target) {
                left = mid + 1;               // mid 已检查，排除
            } else if (nums[mid] > target) {
                right = mid - 1;              // mid 已检查，排除
            } else {
                return mid;
            }
        }
        return -1;
    }
};

// 写法二：左闭右开 [left, right)（对照用）
class Solution2 {
public:
    int search(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size();              // right 不在区间内

        while (left < right) {                // [left, left) 为空即停止
            int mid = left + ((right - left) / 2);
            if (nums[mid] < target) {
                left = mid + 1;
            } else if (nums[mid] > target) {
                right = mid;                  // 右开，right = mid 即排除 mid
            } else {
                return mid;
            }
        }
        return -1;
    }
};

// 内置测试：两种写法都要通过
static int runTests() {
    struct Case { vector<int> nums; int target; int expected; string name; };
    vector<Case> cases = {
        {{-1, 0, 3, 5, 9, 12}, 9, 4, "示例1：存在"},
        {{-1, 0, 3, 5, 9, 12}, 2, -1, "示例2：不存在（在中间）"},
        {{5}, 5, 0, "单元素：命中"},
        {{5}, 3, -1, "单元素：未命中"},
        {{1, 3, 5, 7}, 1, 0, "目标在最左"},
        {{1, 3, 5, 7}, 7, 3, "目标在最右"},
        {{1, 3, 5, 7}, 0, -1, "比所有元素都小"},
        {{1, 3, 5, 7}, 8, -1, "比所有元素都大"},
        {{-9999, 9999}, 9999, 1, "取值边界"},
    };

    Solution s1;
    Solution2 s2;
    int failed = 0;
    for (auto& c : cases) {
        int r1 = s1.search(c.nums, c.target);
        int r2 = s2.search(c.nums, c.target);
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
    while (cin >> n) {                        // 多组输入，读到 EOF 结束
        vector<int> nums(n);
        for (int i = 0; i < n; ++i) cin >> nums[i];
        int target;
        cin >> target;
        cout << sol.search(nums, target) << '\n';
    }
    return 0;
}
