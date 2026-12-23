#include <iostream>
#include <vector>
using namespace std;

struct Result {
    double sum;
    int l, r;
};

Result maxSub(const vector<double>& a, int l, int r) {
    if (l == r) return {a[l], l, r};

    int mid = l + (r - l) / 2;
    Result leftBest = maxSub(a, l, mid);
    Result rightBest = maxSub(a, mid + 1, r);

    double cur = 0.0, leftSum = a[mid];
    int best_l = mid;
    for (int i = mid; i >= l; i--) {
        cur += a[i];
        if (cur > leftSum) {
            leftSum = cur;
            best_l = i;
        }
    }

    cur = 0.0;
    double rightSum = a[mid + 1];
    int best_r = mid + 1;
    for (int i = mid + 1; i <= r; i++) {
        cur += a[i];
        if (cur > rightSum) {
            rightSum = cur;
            best_r = i;
        }
    }

    Result crossBest{leftSum + rightSum, best_l, best_r};
    Result best = leftBest;
    if (rightBest.sum > best.sum) best = rightBest;
    if (crossBest.sum > best.sum) best = crossBest;
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n) || n <= 0) return 0;
    vector<double> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    Result ans = maxSub(a, 1, n);
    cout << ans.sum << " " << ans.l << " " << ans.r << "\n";
    return 0;
}