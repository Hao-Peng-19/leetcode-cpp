# LeetCode 刷题（C++，代码随想录顺序）

求职准备用。刷题顺序按 [代码随想录 leetcode-master](https://github.com/youngyangyang04/leetcode-master)，每道题一个 `.cpp` 文件，能直接在本地编译运行。完整题单和进度在 [`progress.md`](progress.md)。

## 目录结构（按顺序刷）

| 文件夹 | 章节 | 题数 |
|---|---|---|
| `01_Array` | 数组 | 7 |
| `02_Linked_List` | 链表 | 7 |
| `03_Hash_Table` | 哈希表 | 9 |
| `04_String` | 字符串（含 KMP） | 7 |
| `05_Two_Pointers` | 双指针（复习章，重做前面的题） | 10 |
| `06_Stack_Queue` | 栈与队列 | 7 |
| `07_Binary_Tree` | 二叉树 | 26 |
| `08_Backtracking` | 回溯 | 15 |
| `09_Greedy` | 贪心 | 17 |
| `10_Dynamic_Programming` | 动态规划（基础 / 背包 / 打家劫舍 / 股票 / 子序列） | 41 |
| `11_Monotonic_Stack` | 单调栈 | 5 |
| `12_Graph` | 图论（卡码网 ACM 模式） | 21 |

每章先读随想录对应的理论文章，再按顺序做题，做完看一遍该章的总结篇。

## 文件命名

- LeetCode 题：`题号四位_英文小写下划线.cpp`，例如 `0704_binary_search.cpp`
- 卡码网题：`km题号_英文.cpp`，例如 `km0058_range_sum.cpp`
- 双指针章重做的题：在文件名后加 `_tp`，例如 `0027_remove_element_tp.cpp`

## 两个模板

- `template.cpp`：LeetCode 核心代码模式，只写 `Solution` 类，`main` 里自己构造测试
- `template_acm.cpp`：ACM 模式（卡码网、很多国内笔试），自己读输入、打输出

## 新题流程

1. 复制对应模板到章节文件夹并改名
2. 先在注释里写思路和复杂度，再写代码
3. 加几组测试，包括边界情况（空输入、单元素、重复值、负数等）
4. 本地跑通后再提交
5. 在 `progress.md` 里记一笔

## 编译运行

```bash
g++ -std=c++17 -O2 -Wall 0704_binary_search.cpp -o run && ./run
# ACM 模式可以把输入放在文件里：./run < in.txt
```

Windows（MinGW）下最后一步用 `run.exe`。

## 面试时要能说清楚的

- 暴力解是什么、复杂度多少
- 优化思路是怎么来的（哪个瓶颈被什么数据结构解决了）
- 最终的时间 / 空间复杂度
- 边界情况怎么处理

## 每日更新

```bash
git add .
git commit -m "day N: 704 二分查找, 27 移除元素"
git push
```
