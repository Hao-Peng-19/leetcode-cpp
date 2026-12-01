/*
 * 69. x 的平方根  https://leetcode.cn/problems/sqrtx/
 * 章节：01 数组（704 二分查找的相关题）｜ 状态：🟡 能通过但第一版不是二分（2026-12-01）
 *
 * 题意：给非负整数 x（0 <= x <= 2^31 - 1），返回 √x 的整数部分。
 *       不能用 pow(x, 0.5)、sqrt 等内置函数。
 *
 * ==================== 为什么是二分题 ====================
 *   答案 = 满足 k * k <= x 的【最大】整数 k。
 *   把 k = 0, 1, 2, ... 排开，看 k*k <= x 是否成立（以 x = 8 为例）：
 *       k:        0  1  2  3  4  5 ...
 *       k*k<=8?   ✓  ✓  ✓  ✗  ✗  ✗ ...
 *                       ↑ 答案 = 2
 *   k*k 单调递增 → 一定是「前面全 ✓、后面全 ✗」→ 二分找分界点。
 *   二分不一定是在数组里找数，本质是在【有单调性的范围】里找边界。
 *
 * ==================== 我的第一版（能过，但不是二分） ====================
 *   i 从 x/2 开始，i*i > x 就 i /= 2，否则 ++i 往上走。
 *   折半后 i 可能只有 √x 的一半，再一步步 ++ 要走约 √x/2 步 → O(√x)。
 *   x = 2^31-1 时要走一万多步，二分只要约 31 步。
 *
 * ==================== 解法一：二分，左闭右闭 + ans 记录（主解） ====================
 *   区间 [0, x]，while (left <= right)，和 704 同一套写法。
 *   和 704 的区别：不是「等于就返回」，而是找满足条件的最大值：
 *     mid*mid <= x → 先 ans = mid 记下来，再 left = mid + 1 去右边找更大的
 *     mid*mid >  x → right = mid - 1
 *
 * ==================== 解法二：二分，收缩到一点（题解写法） ====================
 *   right = x/2 + 1，while (left < right)，不用 ans，最后返回 left。
 *     mid*mid >  x → right = mid - 1
 *     mid*mid <= x → left = mid      （mid 留在区间里，所以不会丢答案）
 *   关键：写了 left = mid，就必须取【右中点】 mid = left + (right - left + 1) / 2。
 *     否则区间剩两个数时（如 left=0, right=1），左中点 mid = left，
 *     执行 left = mid 区间不缩小 → 死循环。
 *     规律：left = mid 配右中点；right = mid 配左中点。
 *
 *   right 为什么能从 x/2 开始：
 *     x >= 4 时 √x <= x/2（解 (x/2)^2 >= x 得 x >= 4）；
 *     x = 2, 3 时 √x 取整 = 1 = x/2，也够。
 *     坑在 x = 1：x/2 = 0，区间 [0,0] 只查了 0，会返回 0（应为 1）。
 *     所以要么特判 x < 2，要么 right = x/2 + 1。
 *     收益只有省 1 轮循环，面试写 right = x 最稳。
 *
 * ==================== 解法三：牛顿迭代（整数版） ====================
 *   把求 √a 变成解 f(r) = r^2 - a = 0。在 r0 处作切线，与 x 轴交点为新的 r：
 *     f(r0) + (r - r0) * f'(r0) = 0,  f'(r) = 2r
 *     → r = r0 - (r0^2 - a) / (2 r0) = (r0 + a / r0) / 2
 *   直观：r0 > √a 时 a/r0 < √a，真根夹在两者之间，取平均更接近。
 *   整数版：r 从 x 开始，while (r*r > x) r = (r + x/r) / 2;
 *     从根上方出发，每步严格减小，且不会跳到 ⌊√x⌋ 下面（均值不等式），
 *     所以第一次 r*r <= x 时 r 就是答案。x = 0 时不进循环，不会除以 0。
 *   为什么不用浮点版：要自己定停止精度，且浮点误差可能让 3 变成 2.9999 → 取整成 2。
 *   特点：二次收敛，接近答案后每步正确位数翻倍。
 *
 * 复杂度：
 *   解法一 / 二：时间 O(log x)，空间 O(1)
 *   解法三：时间约 O(log x)（前期每步约减半，后期二次收敛），空间 O(1)
 *
 * 易错点：
 *   1. mid * mid 在 int 下会溢出 → 用 long long（或比较 mid <= x / mid，要防 mid = 0）
 *   2. 解法一不能「等于就 return」以外什么都不记，要用 ans 记录最后一个满足条件的 mid
 *   3. 解法二 left = mid 必须配右中点，否则死循环
 *   4. right = x/2 时 x = 1 会错
 *
 * 面试怎么答：先写解法一（这题考的就是二分），写完补一句「还可以牛顿迭代，收敛更快」，
 *             被追问再推公式。
 *
 * 输入格式（可连续多组，读到 EOF 结束）：每行一个 x
 * 输出：每组一行，√x 的整数部分
 *
 * 样例输入：
 *   4
 *   8
 * 样例输出：
 *   2
 *   2
 *
 * 编译运行：g++ -std=c++17 -O2 -Wall 0069_sqrtx.cpp -o run
 *   ./run < input.txt     按输入格式读数据
 *   ./run test            跑内置测试（含边界情况，并和暴力解逐个对拍）
 */
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 解法一：二分，左闭右闭 [left, right] + ans 记录（主解）
class Solution {
public:
    int mySqrt(int x) {
        int left = 0, right = x, ans = 0;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if ((long long)mid * mid <= x) {
                ans = mid;              // mid 满足条件，先记下来
                left = mid + 1;         // 再去右边找更大的
            } else {
                right = mid - 1;        // mid 太大，往左缩
            }
        }
        return ans;
    }
};

// 解法二：二分，while (left < right) 收缩到一点，右中点（题解写法）
class Solution2 {
public:
    int mySqrt(int x) {
        long long left = 0, right = x / 2 + 1;     // +1 照顾 x = 1
        while (left < right) {
            long long mid = left + (right - left + 1) / 2;   // 右中点，防死循环
            if (mid * mid > x) {
                right = mid - 1;
            } else {
                left = mid;             // mid 满足条件，保留在区间里
            }
        }
        return (int)left;
    }
};

// 解法三：牛顿迭代（整数版）
class Solution3 {
public:
    int mySqrt(int x) {
        long long r = x;
        while (r * r > x) {
            r = (r + x / r) / 2;
        }
        return (int)r;
    }
};

// 暴力对拍用：从小往大试，O(√x)
static int bruteSqrt(int x) {
    long long k = 0;
    while ((k + 1) * (k + 1) <= x) ++k;
    return (int)k;
}

static int runTests() {
    struct Case { int x; int expected; string name; };
    vector<Case> cases = {
        {4, 2, "示例1：完全平方数"},
        {8, 2, "示例2：取整"},
        {0, 0, "边界：0"},
        {1, 1, "边界：1（right = x/2 的坑）"},
        {2, 1, "x = 2"},
        {3, 1, "x = 3"},
        {9, 3, "完全平方数 9"},
        {2147395599, 46339, "大数：46340^2 - 1"},
        {2147395600, 46340, "大数：46340^2"},
        {2147483647, 46340, "最大值 2^31 - 1（防溢出）"},
    };

    Solution s1;
    Solution2 s2;
    Solution3 s3;
    int failed = 0;
    for (auto& c : cases) {
        int r1 = s1.mySqrt(c.x), r2 = s2.mySqrt(c.x), r3 = s3.mySqrt(c.x);
        bool ok = (r1 == c.expected && r2 == c.expected && r3 == c.expected);
        if (!ok) ++failed;
        cout << (ok ? "[PASS] " : "[FAIL] ") << c.name << "  期望=" << c.expected
             << " 解法一=" << r1 << " 解法二=" << r2 << " 解法三=" << r3 << '\n';
    }

    // 对拍：0 ~ 100000 逐个和暴力解比较
    int diff = 0;
    for (int x = 0; x <= 100000; ++x) {
        int b = bruteSqrt(x);
        if (s1.mySqrt(x) != b || s2.mySqrt(x) != b || s3.mySqrt(x) != b) {
            if (diff < 5) cout << "[FAIL] 对拍 x=" << x << " 暴力=" << b << '\n';
            ++diff;
        }
    }
    cout << (diff == 0 ? "[PASS] " : "[FAIL] ") << "对拍 0~100000，不一致个数=" << diff << '\n';
    if (diff) ++failed;

    cout << (failed == 0 ? "全部通过" : "有失败用例：" + to_string(failed)) << '\n';
    return failed == 0 ? 0 : 1;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "test") {
        return runTests();
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x;
    Solution sol;
    while (cin >> x) {
        cout << sol.mySqrt(x) << '\n';
    }
    return 0;
}
