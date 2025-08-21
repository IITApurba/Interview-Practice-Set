#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

int n;
int a[100005];

int max_prdt[100005];
int min_prdt[100005];


int rec(int i, int M)
{
    //base case

    //pruning

    // cache check

    // transition

    // save and return
}

void solve()
{
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    memset(max_prdt, -1e18, sizeof(max_prdt));
    memset(min_prdt, 1e18, sizeof(min_prdt));

    int ans = a[0];

    for (int i = 0; i < n; i++)
    {
        int val = rec(i, +1);
        ans = max(ans, val);
    }

    cout << ans << endl;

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