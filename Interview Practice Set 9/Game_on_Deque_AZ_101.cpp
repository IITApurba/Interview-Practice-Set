#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

void solve()
{
    int N, Q;
    cin >> N >> Q;
    deque<int> dq(N);
    for (int i = 0; i < N; i++)
        cin >> dq[i];

    // 1) Precompute the first N operations
    vector<pair<int, int>> ans(N + 1);
    for (int i = 1; i <= N; i++)
    {
        int a = dq.front();
        dq.pop_front();
        int b = dq.front();
        dq.pop_front();
        ans[i] = {a, b};
        if (a > b)
        {
            dq.push_front(a);
            dq.push_back(b);
        }
        else
        {
            dq.push_front(b);
            dq.push_back(a);
        }
    }

    // 2) Extract the cycle of the remaining N-1 elements
    int mx = dq.front(); // this is the global max
    dq.pop_front();
    vector<int> cycle;
    while (!dq.empty())
    {
        cycle.push_back(dq.front());
        dq.pop_front();
    }
    // cycle.size() == N-1

    // 3) Answer queries
    while (Q--)
    {
        long long X;
        cin >> X;
        if (X <= N)
        {
            auto [u, v] = ans[X];
            cout << u << " " << v << "\n";
        }
        else
        {
            // cycle repeats every (N-1)
            long long idx = (X - N - 1) % (N - 1);
            cout << mx << " " << cycle[idx] << "\n";
        }
    }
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
