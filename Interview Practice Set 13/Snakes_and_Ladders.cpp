#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, m;
int board[101];

void solve()
{
    for (int i = 1; i <= 100; i++)
        board[i] = i;

    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int x, y;
        cin >> x >> y;
        board[x] = y; // ladder
    }

    cin >> m;
    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> x >> y;
        board[x] = y; // snake
    }

    vector<int> dist(101, LLONG_MAX);
    queue<int> q;
    dist[1] = 0;
    q.push(1);

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        for (int d = 1; d <= 6; d++)
        {
            int v = u + d;
            if (v > 100)
                continue;
            int dest = board[v];
            if (dist[dest] > dist[u] + 1)
            {
                dist[dest] = dist[u] + 1;
                q.push(dest);
            }
        }
    }

    cout << (dist[100] == LLONG_MAX ? -1 : dist[100]) << "\n";
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}
