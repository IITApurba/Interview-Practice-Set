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
    int arr[n];
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    stack<int> s;

    int mxArea = 0;

    for (int i = 0; i <= n; i++)
    {
        int curr_height = (i == n) ? 0 : arr[i];

        while (s.empty() == false && arr[s.top()] >= curr_height)
        {
            int height = arr[s.top()];
            s.pop();
            int width = (s.empty()) ? i : i - s.top() - 1;

            int area = height * width;
            mxArea = max(mxArea, area);
        }
        s.push(i);
    }
    cout << mxArea << "\n";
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