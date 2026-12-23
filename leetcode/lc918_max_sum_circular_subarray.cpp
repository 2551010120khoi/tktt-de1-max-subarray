// LeetCode 918 - Maximum Sum Circular Subarray  (đề: https://leetcode.com/problems/maximum-sum-circular-subarray/)
// Đáp án = max( Kadane thường, tổng - (dãy con nhỏ nhất) ). Nếu mọi phần tử âm thì chỉ lấy Kadane thường
// (vì tổng - min ứng với dãy con rỗng, không hợp lệ). Mã do nhóm tự viết.
// Khi nộp lên LeetCode: chỉ copy phần class Solution, bỏ hàm main.
// Chạy trên máy: nhập n, rồi n số nguyên; in đáp án.  Ví dụ:  4  /  1 -2 3 -2   ->  3
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int curMax = nums[0], best = nums[0], curMin = nums[0], worst = nums[0], total = nums[0];
        for (size_t i = 1; i < nums.size(); i++) {
            curMax = max(nums[i], curMax + nums[i]); best = max(best, curMax);
            curMin = min(nums[i], curMin + nums[i]); worst = min(worst, curMin);
            total += nums[i];
        }
        if (best < 0) return best;          // toàn âm
        return max(best, total - worst);
    }
};

int main() {
    int n;
    cout << "nhap so nguyen n:";
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    cout << "nhap n so nguyen: ";
    for (auto& x : nums) cin >> x;
    cout << Solution().maxSubarraySumCircular(nums) << endl;
    return 0;
}
