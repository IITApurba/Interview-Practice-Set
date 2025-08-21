#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

void solve() {
    int n,k;
    cin >> n >> k;

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = (ans + k) % i;
    }
    cout << ans + 1 << endl;

}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;

    while (t--)
        solve();

    return 0;
}