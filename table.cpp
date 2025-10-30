#include <bits/stdc++.h>

using namespace std;
typedef long double ld;
const ld eps = .001;

int main() {
    int t; cin >> t;
    while (t--) {
        int n, k; cin >> n >> k;
        vector<pair<ld, ld>> points(n);
        for (int i = 0; i < n; ++i) cin >> points[i].first >> points[i].second;

        ld thetaSum = (k - 2) * 180;
        long long cnt = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                if (check()) cnt++;
            }
        }

        cout << cnt / (k * 2) << endl;
    }
}