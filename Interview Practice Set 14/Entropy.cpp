#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];

    sort(a.begin(), a.end());
    // initial entropy
    int ans = a[n - 1] - a[0];

    // consider each partition
    for (int i = 0; i < n - 1; i++)
    {
        int high = max(a[i] + k, a[n - 1] - k);
        int low = min(a[0] + k, a[i + 1] - k);
        ans = min(ans, high - low);
    }

    cout << ans << "\n";
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    cin >> t;
    while (t--)
        solve();

    return 0;
}
