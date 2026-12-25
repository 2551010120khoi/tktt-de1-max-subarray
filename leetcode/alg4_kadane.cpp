/*
 * GIẢI THUẬT 4 – QUY HOẠCH ĐỘNG (KADANE), thời gian Θ(n), bộ nhớ O(1)
 * ---------------------------------------------------------------------------
 * Chiến lược : quy hoạch động (một lần duyệt).
 * Ý tưởng    : gọi cur[i] = tổng lớn nhất của dãy con kết thúc đúng tại i. Dãy tối ưu kết thúc tại i
 *              hoặc chỉ gồm a[i], hoặc là dãy tối ưu kết thúc tại i−1 nối thêm a[i]:
 *                  cur[i] = max(a[i], cur[i−1] + a[i]).      Đáp án = max_i cur[i].
 *              Chỉ cần nhớ cur của bước trước → O(1) bộ nhớ. Theo dõi điểm bắt đầu để trả về (j,k).
 * Mã giả     : cur = best = a[1]; start = bj = bk = 1
 *              for i = 2..n:
 *                  if cur < 0: cur = a[i], start = i     # bỏ tiền tố âm
 *                  else:       cur = cur + a[i]
 *                  if cur > best: best = cur, (bj,bk) = (start,i)
 * Đúng đắn   : bất biến vòng lặp – sau bước i, cur = tổng lớn nhất của dãy con kết thúc tại i và
 *              best = tổng lớn nhất trong a[1..i]. Mọi dãy con kết thúc tại một i nào đó nên max_i cur[i]
 *              là đáp án. best khởi tạo bằng a[1] (KHÔNG phải 0) nên đúng cả khi mọi phần tử đều âm.
 * Độ phức tạp: một vòng for, hằng số phép toán mỗi bước → Θ(n) mọi dữ liệu; bộ nhớ O(1).
 *              (Ω(n) là cận dưới vì phải đọc mọi phần tử, nên Kadane tối ưu tiệm cận.)
 *
 * Nguồn tham khảo (ý tưởng; mã do nhóm viết lại):
 *  [1] Wikipedia – Maximum subarray problem (Kadane's algorithm):
 *      https://en.wikipedia.org/wiki/Maximum_subarray_problem
 *  [2] J. B. Kadane, "Two Kadane Algorithms for the Maximum Sum Subarray Problem", Algorithms 16(11), 519, 2023:
 *      https://www.mdpi.com/1999-4893/16/11/519   (lịch sử thuật toán)
 *  [3] J. Bentley, "Programming Pearls: Algorithm Design Techniques", CACM 27(9), 1984, tr. 865–873.
 *      https://doi.org/10.1145/358234.381162   ; Bentley, "Programming Pearls", 2nd ed., Addison-Wesley, 2000, Chương 8.
 *  [4] D. Gries, "A note on a standard strategy for developing loop invariants and loops",
 *      Science of Computer Programming 2(3), 1982, tr. 207–214 (suy ra thuật toán tuyến tính từ bất biến).
 *  [5] M. Goldwasser, "Notes on Maximum Subarray Problem" (Algorithm 5: linear):
 *      https://cs.slu.edu/~goldwamh/courses/slu/csci314/2012_Fall/lectures/maxsubarray
 *  [6] LeetCode 53 – Maximum Subarray: https://leetcode.com/problems/maximum-subarray/
 *
 * Biên dịch & chạy:
 *   g++ -O2 -std=c++17 src/alg4_kadane.cpp -o bin/alg4_kadane
 *   ./bin/alg4_kadane [file | -]              # n <= 20 sẽ in bảng cur/best để chạy tay
 */
#ifndef ALG4_KADANE_DEFS
#define ALG4_KADANE_DEFS
#include "common.hpp"

namespace ms {
template <bool C> Res kadane(const std::vector<double>& a) {
    int n = (int)a.size();
    double cur = a[0], best = a[0];
    int curStart = 0, bj = 0, bk = 0;
    for (int i = 1; i < n; i++) {
        if (cur < 0) { cur = a[i]; curStart = i; }   // bỏ tiền tố âm
        else cur += a[i];
        MS_CNT(3);                                   // so sánh cur<0, cộng/gán, so sánh cur>best
        if (cur > best) { best = cur; bj = curStart; bk = i; }
    }
    return {best, bj, bk};
}
inline void trace_kadane(const std::vector<double>& a) {
    std::printf("\nBang chay tay Kadane:\n  i      a    cur   best\n");
    double cur = a[0], best = a[0];
    std::printf("%3d %6g %6g %6g\n", 1, a[0], cur, best);
    for (size_t i = 1; i < a.size(); i++) {
        cur = (cur < 0) ? a[i] : cur + a[i];
        if (cur > best) best = cur;
        std::printf("%3zu %6g %6g %6g\n", i + 1, a[i], cur, best);
    }
}
}  // namespace ms
#endif

#ifndef MS_NO_MAIN
int main(int argc, char** argv) {
    auto a = read_or_default(argc, argv, {-2, 1, -3, 4, -1, 2, 1, -5, 4});
    ms::OPS = 0;
    auto r = ms::kadane<true>(a);
    print_result("Giai thuat 4: Quy hoach dong - Kadane O(n)", r, ms::OPS, a.size());
    if (a.size() <= 20) ms::trace_kadane(a);
    return 0;
}
#endif
