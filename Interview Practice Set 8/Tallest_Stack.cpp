#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

bool canPlace(tuple<int, int, int> &a, tuple<int, int, int> &b)
{
    return get<0>(a) > get<0>(b) && get<1>(a) > get<1>(b);
}

void solve()
{
    int n;
    cin >> n;

    vector<int> l(n), h(n), w(n);
    vector<tuple<int, int, int>> boxes;

    for (int i = 0; i < n; i++)
        cin >> l[i] >> h[i] >> w[i];

    for (int i = 0; i < n; i++)
    {
        vector<tuple<int, int, int>> rotations = {
            {l[i], w[i], h[i]},
            {h[i], l[i], w[i]},
            {w[i], h[i], l[i]}};

        for (auto &[a, b, c] : rotations)
        {
            int L = max(a, b);
            int W = min(a, b);
            boxes.push_back({L, W, c});
        }
    }

    // Sort by decreasing base area (length * width)
    sort(boxes.begin(), boxes.end(), [](const auto &a, const auto &b)
         { return get<0>(a) * get<1>(a) > get<0>(b) * get<1>(b); });

    int m = boxes.size();
    vector<int> dp(m);

    for (int i = 0; i < m; i++)
    {
        dp[i] = get<2>(boxes[i]); // Initial height of box i
        for (int j = 0; j < i; j++)
        {
            if (canPlace(boxes[j], boxes[i]))
            {
                dp[i] = max(dp[i], dp[j] + get<2>(boxes[i]));
            }
        }
    }

    cout << *max_element(dp.begin(), dp.end()) << "\n";
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    while (t--)
        solve();

    return 0;
}
