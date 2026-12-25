// LeetCode 53 - Maximum Subarray  (đề: https://leetcode.com/problems/maximum-subarray/)
// Ý tưởng: Kadane O(n), O(1) bộ nhớ (xem src/alg4_kadane.cpp; Wikipedia - Maximum subarray problem). Mã do nhóm tự viết.
// Khi nộp lên LeetCode: chỉ copy phần class Solution, bỏ hàm main.
// Chạy trên máy: nhập n, rồi n số nguyên; chương trình in đáp án.  Ví dụ:  9  /  -2 1 -3 4 -1 2 1 -5 4   ->  6
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int cur = nums[0], best = nums[0];
        for (size_t i = 1; i < nums.size(); i++) {
            cur = max(nums[i], cur + nums[i]);
            best = max(best, cur);
        }
        return best;
    }
};

int main() {
    int n;
    cout << "nhap n:";
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    cout << "nhap n so nguyen: ";
    for (auto& x : nums) cin >> x;
    cout << Solution().maxSubArray(nums) << endl;
    return 0;
}
