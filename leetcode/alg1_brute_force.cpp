/*
 * GIẢI THUẬT 1 – VÉT CẠN (Brute force), thời gian Θ(n³), bộ nhớ O(1)
 * ---------------------------------------------------------------------------
 * Chiến lược : vét cạn.
 * Ý tưởng    : duyệt mọi cặp (j,k) với 1 ≤ j ≤ k ≤ n, tính S(j,k) = a[j]+...+a[k]
 *              bằng cách cộng lại từ đầu (vòng for thứ ba), giữ cặp có tổng lớn nhất.
 * Mã giả     : best = a[1]
 *              for j = 1..n
 *                for k = j..n
 *                  s = 0; for i = j..k: s += a[i]
 *                  if s > best: best = s, (bj,bk) = (j,k)
 * Đúng đắn   : mọi dãy con liên tiếp (j,k) đều được xét đúng một lần, nên dãy tốt nhất
 *              chắc chắn được xét; "best" luôn là max của các tổng đã xét (bất biến vòng lặp).
 *              Khởi tạo best = a[1] (không phải 0) nên đúng cả khi mọi phần tử đều âm.
 * Độ phức tạp: số phép cộng = Σj Σk (k-j+1) = n(n+1)(n+2)/6 = Θ(n³), mọi dữ liệu như nhau
 *              (tốt nhất = xấu nhất = trung bình). Bộ nhớ phụ O(1).
 *
 * Nguồn tham khảo (ý tưởng/thuật toán; mã C++ do nhóm viết lại, không sao chép):
 *  [1] Wikipedia – Maximum subarray problem: https://en.wikipedia.org/wiki/Maximum_subarray_problem
 *  [2] J. Bentley, "Programming Pearls: Algorithm Design Techniques", CACM 27(9), 1984, tr. 865–873.
 *      https://doi.org/10.1145/358234.381162  (thuật toán 1: lập phương)
 *  [3] M. Goldwasser, "Notes on Maximum Subarray Problem" (Algorithm 1: A Cubic Algorithm):
 *      https://cs.slu.edu/~goldwamh/courses/slu/csci314/2012_Fall/lectures/maxsubarray
 *  [4] HKUST COMP3711H, "Lecture 1b: The Maximum Contiguous Subarray Problem":
 *      https://cse.hkust.edu.hk/mjg_lib/Classes/COMP3711H_Fall16/lectures/L01b_Max_Contig_Subarray.pdf
 *
 * Biên dịch & chạy (từ thư mục gốc):
 *   g++ -O2 -std=c++17 src/alg1_brute_force.cpp -o bin/alg1_brute_force
 *   ./bin/alg1_brute_force                      # chạy ví dụ mặc định 9 phần tử (đáp án 6 tại (4,7))
 *   ./bin/alg1_brute_force data/inputs/array_random_n1000.txt   # chạy trên file dữ liệu
 *   echo "3 -1 2" | ./bin/alg1_brute_force -    # đọc từ stdin
 */
#ifndef ALG1_BRUTE_FORCE_DEFS
#define ALG1_BRUTE_FORCE_DEFS
#include "common.hpp"

namespace ms {
template <bool C> Res brute3(const std::vector<double>& a) {
    int n = (int)a.size();
    Res b{a[0], 0, 0};
    for (int j = 0; j < n; j++)
        for (int k = j; k < n; k++) {
            double s = 0;
            for (int i = j; i <= k; i++) { s += a[i]; MS_CNT(1); }  // 1 phép cộng
            MS_CNT(1);                                              // 1 phép so sánh
            if (s > b.sum) b = {s, j, k};
        }
    return b;
}
// In bảng S(j,k) để chạy tay (n nhỏ).
inline void trace_brute3(const std::vector<double>& a) {
    int n = (int)a.size();
    std::printf("\nBang S(j,k) (hang j, cot k, chi so tu 1):\n      ");
    for (int k = 0; k < n; k++) std::printf("%7d", k + 1);
    std::printf("\n");
    for (int j = 0; j < n; j++) {
        std::printf("j=%3d ", j + 1);
        double s = 0;
        for (int k = 0; k < n; k++) {
            if (k < j) { std::printf("%7s", "."); continue; }
            s = 0; for (int i = j; i <= k; i++) s += a[i];
            std::printf("%7g", s);
        }
        std::printf("\n");
    }
}
}  // namespace ms
#endif

#ifndef MS_NO_MAIN
int main(int argc, char** argv) {
    auto a = read_or_default(argc, argv, {-2, 1, -3, 4, -1, 2, 1, -5, 4});
    ms::OPS = 0;
    auto r = ms::brute3<true>(a);
    print_result("Giai thuat 1: Vet can O(n^3)", r, ms::OPS, a.size());
    if (a.size() <= 12) ms::trace_brute3(a);
    return 0;
}
#endif
