#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int firstNZ = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] != 0) {
            firstNZ = i;
            break;
        }
    }

    int lastNZ = -1;
    for (int i = n-1; i >= 0; i--) {
        if (arr[i] != 0) {
            lastNZ = i;
            break;
        }
    }

    if (firstNZ == -1) {
        cout << 0 << "\n";
        return 0;
    }

    vector<int> arr2(lastNZ - firstNZ + 1);
    for (int i = firstNZ; i <= lastNZ; i++) {
        arr2[i] = arr[i];
    }

    n = lastNZ - firstNZ + 1;
    vector<vector<int>> dp(n, vector<int>(n, 1e9));

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            bool good = true;
            int num = arr2[i];
            for (int k = i; k < j + 1; k++) {
                if (arr2[k] != num) good = false;
            }
            if (good) {
                dp[i][j] = 1;
            }
        }
    }

    for (int length = 2; length <= n; length++) {
        for (int ind = 0; ind <= n - length; ind++) {
            for (int split = ind; split < ind+length-1; split++) {
                if (arr2[ind] != arr2[ind+length-1]) {
                    dp[ind][ind+length-1] = min(dp[ind][ind+length-1], dp[ind][split] + dp[split+1][ind+length-1]);
                } else {
                    dp[ind][ind+length-1] = min(dp[ind][ind+length-1], dp[ind][split] + dp[split+1][ind+length-1] - 1);
                }
            }
        }
    }
    
    cout << dp[0][n-1] << "\n";
}