/*
 * GIẢI THUẬT 2 – VÉT CẠN CẢI TIẾN DÙNG TỔNG TIỀN TỐ, thời gian Θ(n²), bộ nhớ O(n)
 * ---------------------------------------------------------------------------
 * Chiến lược : biến đổi để trị / "tái sử dụng dữ liệu" (tính trước tổng tiền tố) trên khung vét cạn.
 * Ý tưởng    : đặt P[0] = 0, P[i] = a[1]+...+a[i]. Khi đó S(j,k) = P[k] − P[j−1] tính trong O(1),
 *              nên chỉ còn hai vòng for lồng nhau.
 * Mã giả     : P[0] = 0; for i = 1..n: P[i] = P[i-1] + a[i]
 *              best = a[1]
 *              for j = 1..n: for k = j..n:
 *                  s = P[k] − P[j−1]; if s > best: best = s, (bj,bk) = (j,k)
 * Đúng đắn   : S(j,k) = Σ a[i] (i=j..k) = P[k] − P[j−1] theo định nghĩa của P; các cặp (j,k)
 *              được xét giống giải thuật 1 nên kết luận tương tự. best khởi tạo a[1] → đúng khi toàn âm.
 * Độ phức tạp: xây P: n phép cộng; hai vòng for: n(n+1)/2 cặp, mỗi cặp O(1) → Θ(n²) mọi dữ liệu.
 *              Bộ nhớ: mảng P kích thước n+1 → O(n).
 * Lưu ý      : với số thực dấu phẩy động, P[k]−P[j−1] có thể sai số làm tròn nhỏ so với cộng trực tiếp;
 *              bộ kiểm thử dùng số nguyên để so sánh chính xác.
 *
 * Nguồn tham khảo (ý tưởng; mã do nhóm viết lại):
 *  [1] J. Bentley, "Programming Pearls: Algorithm Design Techniques", CACM 27(9), 1984, tr. 865–873
 *      (thuật toán bình phương dùng tổng tích lũy). https://doi.org/10.1145/358234.381162
 *  [2] M. Goldwasser, "Notes on Maximum Subarray Problem" (Algorithm 2 & 3: quadratic):
 *      https://cs.slu.edu/~goldwamh/courses/slu/csci314/2012_Fall/lectures/maxsubarray
 *  [3] HKUST COMP3711H, "Lecture 1b: The Maximum Contiguous Subarray Problem" (Θ(n²) algorithm that reuses data):
 *      https://cse.hkust.edu.hk/mjg_lib/Classes/COMP3711H_Fall16/lectures/L01b_Max_Contig_Subarray.pdf
 *  [4] Wikipedia – Maximum subarray problem: https://en.wikipedia.org/wiki/Maximum_subarray_problem
 *
 * Biên dịch & chạy:
 *   g++ -O2 -std=c++17 src/alg2_prefix_sum.cpp -o bin/alg2_prefix_sum
 *   ./bin/alg2_prefix_sum [file | -]
 */
#ifndef ALG2_PREFIX_SUM_DEFS
#define ALG2_PREFIX_SUM_DEFS
#include "common.hpp"

namespace ms {
template <bool C> Res brute2(const std::vector<double>& a) {
    int n = (int)a.size();
    std::vector<double> P(n + 1, 0.0);
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + a[i];
    MS_CNT(n);                       // n phép cộng khi xây P
    Res b{a[0], 0, 0};
    for (int j = 0; j < n; j++)
        for (int k = j; k < n; k++) {
            double s = P[k + 1] - P[j];
            MS_CNT(2);               // 1 phép trừ + 1 phép so sánh
            if (s > b.sum) b = {s, j, k};
        }
    return b;
}
inline void trace_brute2(const std::vector<double>& a) {
    std::printf("\nMang tong tien to P[0..n]:\n");
    double p = 0; std::printf("P = [0");
    for (double x : a) { p += x; std::printf(", %g", p); }
    std::printf("]\nVi du: S(j,k) = P[k] - P[j-1]\n");
}
}  // namespace ms
#endif

#ifndef MS_NO_MAIN
int main(int argc, char** argv) {
    auto a = read_or_default(argc, argv, {-2, 1, -3, 4, -1, 2, 1, -5, 4});
    ms::OPS = 0;
    auto r = ms::brute2<true>(a);
    print_result("Giai thuat 2: Tong tien to O(n^2)", r, ms::OPS, a.size());
    if (a.size() <= 20) ms::trace_brute2(a);
    return 0;
}
#endif
