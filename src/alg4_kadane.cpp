#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n) || n <= 0) return 0;
    vector<double> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    double cur = a[1], best = a[1];
    int cur_l = 1, best_l = 1, best_r = 1;

    for (int i = 2; i <= n; i++) {
        if (a[i] > cur + a[i]) {
            cur = a[i];
            cur_l = i;
        } else {
            cur += a[i];
        }
        if (cur > best) {
            best = cur;
            best_l = cur_l;
            best_r = i;
        }
    }

    cout << best << " " << best_l << " " << best_r << "\n";
    return 0;
}