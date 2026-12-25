/*
 * MỞ RỘNG BẮT BUỘC – MA TRẬN CON CÓ TỔNG LỚN NHẤT trên ma trận m × n
 * ---------------------------------------------------------------------------
 * Bài toán   : cho ma trận A (m hàng, n cột) số thực; tìm hình chữ nhật (r1,c1)-(r2,c2) có tổng lớn nhất.
 * (a) Vét cạn thuần         : duyệt mọi hình chữ nhật, cộng trực tiếp → O(m³n³) (chỉ dùng để kiểm thử).
 * (b) Vét cạn + tổng tiền tố 2D: P[i][j] = tổng ô (1..i,1..j); tổng hình chữ nhật tính O(1) → O(m²n²), bộ nhớ O(mn).
 * (c) Kadane 2D (đề yêu cầu) : cố định cặp hàng (r1,r2); cộng dồn các hàng r1..r2 thành mảng cột col[1..n]
 *     (cập nhật tăng dần khi r2 tăng, O(n) mỗi bước); chạy Kadane 1D trên col để tìm cặp cột tốt nhất.
 *     Có m(m+1)/2 cặp hàng, mỗi cặp tốn Θ(n) → O(m²n). Nếu m > n thì chuyển vị trước → O(min(m,n)²·max(m,n)).
 *     Bộ nhớ phụ O(n) (không tính ma trận vào).
 * Đúng đắn   : mọi hình chữ nhật xác định bởi cặp hàng (r1,r2) và cặp cột (c1,c2); với cặp hàng cố định,
 *              tổng hình chữ nhật = tổng dãy con col[c1..c2], nên bài toán trở về 1D, mà Kadane giải đúng.
 *
 * Nguồn tham khảo:
 *  [1] Wikipedia – Maximum subarray problem, mục "Generalizations" (Grenander; dùng Kadane làm chương trình con):
 *      https://en.wikipedia.org/wiki/Maximum_subarray_problem
 *  [2] LeetCode 363 – Max Sum of Rectangle No Larger Than K (cùng kỹ thuật cố định cặp hàng, nén cột):
 *      https://leetcode.com/problems/max-sum-of-rectangle-no-larger-than-k/
 *
 * Định dạng file vào: dòng đầu "m n", sau đó m*n số theo từng hàng.
 * Biên dịch & chạy:
 *   g++ -O2 -std=c++17 src/matrix_extension.cpp -o bin/matrix_extension
 *   ./bin/matrix_extension                                   # ví dụ mặc định 4x5 (đáp án 12: hàng 2..3, cột 2..4)
 *   ./bin/matrix_extension data/inputs/matrix_random_50x80.txt
 */
#ifndef MM_DEFS
#define MM_DEFS
#define MS_NO_MAIN
#include "alg4_kadane.cpp"
#undef MS_NO_MAIN
#include <algorithm>

namespace mm {
struct Mat {
    int m, n; std::vector<double> d;
    Mat(int m_ = 0, int n_ = 0) : m(m_), n(n_), d((size_t)m_ * n_, 0.0) {}
    double& operator()(int i, int j) { return d[(size_t)i * n + j]; }
    double operator()(int i, int j) const { return d[(size_t)i * n + j]; }
};
struct MRes { double sum; int r1, c1, r2, c2; };  // góc trên-trái (r1,c1), góc dưới-phải (r2,c2), chỉ số từ 0

inline MRes brute_naive(const Mat& A) {          // O(m^3 n^3)
    MRes b{A(0, 0), 0, 0, 0, 0};
    for (int r1 = 0; r1 < A.m; r1++) for (int r2 = r1; r2 < A.m; r2++)
        for (int c1 = 0; c1 < A.n; c1++) for (int c2 = c1; c2 < A.n; c2++) {
            double s = 0;
            for (int i = r1; i <= r2; i++) for (int j = c1; j <= c2; j++) s += A(i, j);
            if (s > b.sum) b = {s, r1, c1, r2, c2};
        }
    return b;
}
template <bool C> MRes brute_prefix(const Mat& A) {   // O(m^2 n^2)
    int m = A.m, n = A.n;
    std::vector<double> P((size_t)(m + 1) * (n + 1), 0.0);
    auto p = [&](int i, int j) -> double& { return P[(size_t)i * (n + 1) + j]; };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
        p(i + 1, j + 1) = A(i, j) + p(i, j + 1) + p(i + 1, j) - p(i, j);
    MS_CNT(3LL * m * n);
    MRes b{A(0, 0), 0, 0, 0, 0};
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1; r2 < m; r2++)
        for (int c1 = 0; c1 < n; c1++) for (int c2 = c1; c2 < n; c2++) {
            double s = p(r2 + 1, c2 + 1) - p(r1, c2 + 1) - p(r2 + 1, c1) + p(r1, c1);
            MS_CNT(4);   // 3 phép cộng/trừ + 1 so sánh
            if (s > b.sum) b = {s, r1, c1, r2, c2};
        }
    return b;
}
template <bool C> MRes kadane2d_core(const Mat& A) {   // O(m^2 n)
    int m = A.m, n = A.n;
    MRes b{A(0, 0), 0, 0, 0, 0};
    std::vector<double> col(n);
    for (int r1 = 0; r1 < m; r1++) {
        std::fill(col.begin(), col.end(), 0.0);
        for (int r2 = r1; r2 < m; r2++) {
            for (int c = 0; c < n; c++) col[c] += A(r2, c);
            MS_CNT(n);
            ms::Res r = ms::kadane<C>(col);
            MS_CNT(1);
            if (r.sum > b.sum) b = {r.sum, r1, r.j, r2, r.k};
        }
    }
    return b;
}
template <bool C> MRes kadane2d(const Mat& A) {         // chuyển vị nếu m > n
    if (A.m <= A.n) return kadane2d_core<C>(A);
    Mat T(A.n, A.m);
    for (int i = 0; i < A.m; i++) for (int j = 0; j < A.n; j++) T(j, i) = A(i, j);
    MRes r = kadane2d_core<C>(T);
    return {r.sum, r.c1, r.r1, r.c2, r.r2};
}
}  // namespace mm
#endif

#ifndef MM_NO_MAIN
int main(int argc, char** argv) {
    mm::Mat A;
    if (argc < 2) {
        A = mm::Mat(4, 5);
        double v[4][5] = {{-1, -2, -3, 0, -1}, {-3, 4, 2, -1, 2}, {2, -1, 5, 3, -4}, {-2, 0, -3, 1, 1}};
        for (int i = 0; i < 4; i++) for (int j = 0; j < 5; j++) A(i, j) = v[i][j];
    } else {
        std::ifstream f(argv[1]);
        int m, n;
        if (!(f >> m >> n)) { std::fprintf(stderr, "Khong doc duoc file %s\n", argv[1]); return 1; }
        A = mm::Mat(m, n);
        for (auto& x : A.d) if (!(f >> x)) { std::fprintf(stderr, "File thieu du lieu\n"); return 1; }
    }
    std::printf("Ma tran %d x %d\n", A.m, A.n);
    auto show = [&](const char* name, mm::MRes r, long long ops) {
        std::printf("%-34s tong=%g  hang %d..%d, cot %d..%d  (1-based)  ops=", name, r.sum, r.r1 + 1, r.r2 + 1, r.c1 + 1, r.c2 + 1);
        if (ops < 0) std::printf("(khong dem)\n"); else std::printf("%lld\n", ops);
    };
    if ((long long)A.m * A.m * A.n * A.n <= 4000000LL) { auto r = mm::brute_naive(A); show("Vet can thuan O(m^3 n^3)", r, -1); }
    ms::OPS = 0; auto r2 = mm::brute_prefix<true>(A); show("Vet can + tien to 2D O(m^2 n^2)", r2, ms::OPS);
    ms::OPS = 0; auto r3 = mm::kadane2d<true>(A);     show("Kadane 2D O(m^2 n)", r3, ms::OPS);
    return 0;
}
#endif
