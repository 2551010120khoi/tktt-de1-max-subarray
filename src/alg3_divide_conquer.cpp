/*
 * GIẢI THUẬT 3 – CHIA ĐỂ TRỊ, thời gian Θ(n log n), bộ nhớ O(log n)
 * ---------------------------------------------------------------------------
 * Chiến lược : chia để trị.
 * Ý tưởng    : chia dãy a[lo..hi] làm đôi tại mid. Dãy con tốt nhất thuộc đúng MỘT trong ba loại:
 *              (1) nằm hoàn toàn trong a[lo..mid]; (2) nằm hoàn toàn trong a[mid+1..hi];
 *              (3) cắt qua điểm giữa, tức là chứa cả a[mid] và a[mid+1].
 *              Loại (1),(2) giải đệ quy. Loại (3) = (hậu tố tổng lớn nhất kết thúc tại mid)
 *              + (tiền tố tổng lớn nhất bắt đầu tại mid+1), tính bằng 2 lần quét, Θ(n).
 *              Đáp án = max của ba kết quả.
 * Mã giả     : MCS(lo,hi): if lo==hi return (a[lo],lo,lo)
 *                mid = (lo+hi)/2; L = MCS(lo,mid); R = MCS(mid+1,hi)
 *                X = bestSuffix(lo..mid) + bestPrefix(mid+1..hi)
 *                return max(L, R, X)
 * Đúng đắn   : quy nạp theo độ dài đoạn. Cơ sở: 1 phần tử. Bước quy nạp: mọi dãy con (j,k) của đoạn
 *              thuộc đúng một trong 3 loại; (1),(2) tối ưu theo giả thiết quy nạp; ở loại (3) tổng
 *              = (tổng phần j..mid) + (tổng phần mid+1..k), hai phần độc lập nên tối ưu hoá riêng từng phần.
 * Độ phức tạp: T(n) = 2T(n/2) + Θ(n), T(1)=Θ(1). Định lý Thợ: a=2, b=2, f(n)=Θ(n)=Θ(n^{log_b a})
 *              ⇒ T(n) = Θ(n log n) (mọi dữ liệu như nhau). Bộ nhớ: ngăn xếp đệ quy sâu ⌈log2 n⌉ → O(log n).
 *
 * Nguồn tham khảo (ý tưởng; mã do nhóm viết lại):
 *  [1] T. H. Cormen, C. E. Leiserson, R. L. Rivest, C. Stein, "Introduction to Algorithms", 3rd ed.,
 *      MIT Press, 2009, Mục 4.1 "The maximum-subarray problem" (chia để trị, loại cắt qua điểm giữa).
 *  [2] HKUST COMP3711H, "Lecture 1b: The Maximum Contiguous Subarray Problem" (full divide-and-conquer algorithm):
 *      https://cse.hkust.edu.hk/mjg_lib/Classes/COMP3711H_Fall16/lectures/L01b_Max_Contig_Subarray.pdf
 *  [3] M. Goldwasser, "Notes on Maximum Subarray Problem" (Algorithm 4: divide and conquer):
 *      https://cs.slu.edu/~goldwamh/courses/loyola/comp363/2003_Spring/lectures/maxsubarray.html
 *  [4] Wikipedia – Master theorem (analysis of algorithms):
 *      https://en.wikipedia.org/wiki/Master_theorem_(analysis_of_algorithms)
 *  [5] Wikipedia – Maximum subarray problem (Shamos đưa ra thuật toán O(n log n)):
 *      https://en.wikipedia.org/wiki/Maximum_subarray_problem
 *
 * Biên dịch & chạy:
 *   g++ -O2 -std=c++17 src/alg3_divide_conquer.cpp -o bin/alg3_divide_conquer
 *   ./bin/alg3_divide_conquer [file | -]      # n <= 16 sẽ in cây đệ quy để chạy tay
 */
#ifndef ALG3_DIVIDE_CONQUER_DEFS
#define ALG3_DIVIDE_CONQUER_DEFS
#include "common.hpp"

namespace ms {
template <bool C> Res dc_rec(const std::vector<double>& a, int lo, int hi) {
    MS_CNT(1);                                  // 1 lời gọi đệ quy
    if (lo == hi) return {a[lo], lo, lo};
    int mid = lo + (hi - lo) / 2;
    Res L = dc_rec<C>(a, lo, mid);
    Res R = dc_rec<C>(a, mid + 1, hi);
    const double NEG = -std::numeric_limits<double>::infinity();
    double s = 0, bl = NEG; int bj = mid;       // hậu tố lớn nhất kết thúc tại mid
    for (int i = mid; i >= lo; i--) { s += a[i]; MS_CNT(2); if (s > bl) { bl = s; bj = i; } }
    s = 0; double br = NEG; int bk = mid + 1;   // tiền tố lớn nhất bắt đầu tại mid+1
    for (int i = mid + 1; i <= hi; i++) { s += a[i]; MS_CNT(2); if (s > br) { br = s; bk = i; } }
    Res X{bl + br, bj, bk};
    MS_CNT(3);                                  // 1 phép cộng + 2 so sánh chọn max của 3
    Res best = L;
    if (R.sum > best.sum) best = R;
    if (X.sum > best.sum) best = X;
    return best;
}
template <bool C> Res divide(const std::vector<double>& a) { return dc_rec<C>(a, 0, (int)a.size() - 1); }

// Phiên bản in cây đệ quy (chỉ để chạy tay / minh hoạ, không dùng khi đo).
inline Res dc_trace(const std::vector<double>& a, int lo, int hi, int depth) {
    std::string ind(depth * 2, ' ');
    if (lo == hi) { std::printf("%s[%d..%d] 1 phan tu: %g\n", ind.c_str(), lo + 1, hi + 1, a[lo]); return {a[lo], lo, lo}; }
    int mid = lo + (hi - lo) / 2;
    std::printf("%s[%d..%d] chia tai mid=%d\n", ind.c_str(), lo + 1, hi + 1, mid + 1);
    Res L = dc_trace(a, lo, mid, depth + 1), R = dc_trace(a, mid + 1, hi, depth + 1);
    double s = 0, bl = -1e300, br = -1e300; int bj = mid, bk = mid + 1;
    for (int i = mid; i >= lo; i--) { s += a[i]; if (s > bl) { bl = s; bj = i; } }
    s = 0;
    for (int i = mid + 1; i <= hi; i++) { s += a[i]; if (s > br) { br = s; bk = i; } }
    Res X{bl + br, bj, bk}, best = L;
    if (R.sum > best.sum) best = R;
    if (X.sum > best.sum) best = X;
    std::printf("%s  trai=%g  phai=%g  cat-qua-giua=%g+%g=%g (vi tri %d..%d) => max=%g (%d..%d)\n",
                ind.c_str(), L.sum, R.sum, bl, br, X.sum, bj + 1, bk + 1, best.sum, best.j + 1, best.k + 1);
    return best;
}
}  // namespace ms
#endif

#ifndef MS_NO_MAIN
int main(int argc, char** argv) {
    auto a = read_or_default(argc, argv, {-2, 1, -3, 4, -1, 2, 1, -5, 4});
    ms::OPS = 0;
    auto r = ms::divide<true>(a);
    print_result("Giai thuat 3: Chia de tri O(n log n)", r, ms::OPS, a.size());
    if (a.size() <= 16) { std::printf("\nCay de quy:\n"); ms::dc_trace(a, 0, (int)a.size() - 1, 0); }
    return 0;
}
#endif
