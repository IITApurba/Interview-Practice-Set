#include <bits/stdc++.h>
using namespace std;

#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

void solve()
{
    int n;
    cin >> n;
    vector<int> A(n);
    for (int i = 0; i < n; i++)
        cin >> A[i];

    int result = 1;

    for (int i = 0; i < n; i++)
    {
        result *= A[i];

        // Remove trailing zeros
        while (result % 10 == 0)
            result /= 10;

        // Keep only the last 9 digits to prevent overflow
        result %= 1000000000;
    }

    // Find the last non-zero digit
    while (result % 10 == 0)
        result /= 10;

    cout << result % 10 << "\n";
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    // If multiple test cases, uncomment next line
    // cin >> t;

    while (t--)
        solve();

    return 0;
}
