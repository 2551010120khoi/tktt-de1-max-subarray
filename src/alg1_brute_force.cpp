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

    double best = a[1];
    int best_j = 1, best_k = 1;

    for (int j = 1; j <= n; j++) {
        for (int k = j; k <= n; k++) {
            double sum = 0.0;
            for (int i = j; i <= k; i++) sum += a[i];
            if (sum > best) {
                best = sum;
                best_j = j;
                best_k = k;
            }
        }
    }

    cout << best << " " << best_j << " " << best_k << "\n";
    return 0;
}