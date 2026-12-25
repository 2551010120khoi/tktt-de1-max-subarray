// LeetCode 363 - Max Sum of Rectangle No Larger Than K  (đề: https://leetcode.com/problems/max-sum-of-rectangle-no-larger-than-k/)
// Cố định cặp hàng, nén cột -> bài "dãy con có tổng lớn nhất nhưng <= k" giải bằng set + lower_bound.
// Thời gian O(m^2 n log n). Mã do nhóm tự viết (cùng ý tưởng src/matrix_extension.cpp).
// Khi nộp lên LeetCode: chỉ copy phần class Solution, bỏ hàm main.
// Chạy trên máy: nhập m n k, rồi ma trận m x n (từng hàng); in đáp án.
//   Ví dụ:  2 3 2  /  1 0 1  /  0 -2 3   ->  2
#include <algorithm>
#include <climits>
#include <iostream>
#include <set>
#include <vector>
using namespace std;

class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& M, int k) {
        int m = M.size(), n = M[0].size(), best = INT_MIN;
        for (int r1 = 0; r1 < m; r1++) {
            vector<int> col(n, 0);
            for (int r2 = r1; r2 < m; r2++) {
                for (int c = 0; c < n; c++) col[c] += M[r2][c];
                set<int> S{0}; int pre = 0;
                for (int c = 0; c < n; c++) {
                    pre += col[c];
                    auto it = S.lower_bound(pre - k);   // pre - x <= k  <=>  x >= pre - k
                    if (it != S.end()) best = max(best, pre - *it);
                    S.insert(pre);
                }
            }
        }
        return best;
    }
};

int main() {
    int m, n, k;
    cout << "nhap so hang m, cot n, gioi han tong k: ";
    if (!(cin >> m >> n >> k)) return 0;
    vector<vector<int>> M(m, vector<int>(n));
    for (auto& row : M) for (auto& x : row) cin >> x;
    cout << Solution().maxSumSubmatrix(M, k) << endl;
    return 0;
}
