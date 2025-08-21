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
    vector<int> arr(n);
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    int mxWater = 0;
    int leftMax = 0, rightMax = 0;
    vector<int> left(n), right(n);
    for (int i = 0; i < n; i++)
    {
        leftMax = max(leftMax, arr[i]);
        left[i] = leftMax;
    }
    for (int i = n - 1; i >= 0; i--)
    {
        rightMax = max(rightMax, arr[i]);
        right[i] = rightMax;
    }
    for (int i = 0; i < n; i++)
    {
        int waterAtI = min(left[i], right[i]) - arr[i];
        if (waterAtI > 0)
            mxWater += waterAtI;
    }
    cout << mxWater << "\n";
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