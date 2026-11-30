/*
 * 1. Two Sum
 * 链接: https://leetcode.com/problems/two-sum/
 * 难度: Easy
 * 章节: 哈希表（代码随想录）
 *
 * 思路:
 *   暴力: 两层循环枚举所有 (i, j)，O(n^2)。
 *   优化: 瓶颈在“找 target - nums[i] 是否出现过”。用哈希表记录 值 -> 下标，
 *         遍历到 nums[i] 时先查补数是否已在表中，再把自己放进去。
 *         先查后放，保证不会把同一个元素用两次。
 *
 * 复杂度:
 *   时间 O(n)
 *   空间 O(n)
 *
 * 易错点:
 *   - 重复值，如 [3,3], target=6：先查后放就能正确处理
 *   - 返回的是下标，不是值
 */

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen;  // 值 -> 下标
        for (int i = 0; i < (int)nums.size(); ++i) {
            auto it = seen.find(target - nums[i]);
            if (it != seen.end()) return {it->second, i};
            seen[nums[i]] = i;
        }
        return {};  // 题目保证有解，不会走到这里
    }
};

// ---------- 本地测试 ----------
template <typename T>
void print(const vector<T>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); ++i) cout << (i ? "," : "") << v[i];
    cout << "]\n";
}

int main() {
    Solution s;
    vector<int> a = {2, 7, 11, 15};
    print(s.twoSum(a, 9));   // [0,1]
    vector<int> b = {3, 2, 4};
    print(s.twoSum(b, 6));   // [1,2]
    vector<int> c = {3, 3};
    print(s.twoSum(c, 6));   // [0,1]
    return 0;
}
