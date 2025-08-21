#include <bits/stdc++.h>
using namespace std;
#define int long long

const int mod = 1e9 + 7;


void solve()
{
    int n, m;
    cin >> n >> m;

    int total_positions = n * m;
    int total_pairs = total_positions * (total_positions - 1);

    int attacking_pairs = 0;
    if (n >= 2 && m >= 3)
        attacking_pairs += 4 * (n - 1) * (m - 2)% mod;
    if (n >= 3 && m >= 2)
        attacking_pairs += 4 * (n - 2) * (m - 1)% mod;

    int valid_pairs = total_pairs - attacking_pairs;

    valid_pairs = (valid_pairs + mod) % mod;
    
    cout << valid_pairs << '\n';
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
