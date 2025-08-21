#include <bits/stdc++.h>
using namespace std;

#define int long long

const int MOD = 1e9 + 7;

int fast_pow(int base, int exp)
{
    int result = 1;
    while (exp > 0)
    {
        if (exp % 2)
            result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return result;
}

int findMaxProd(int n)
{
    if (n <= 3)
        return n - 1;

    int q = n / 3;
    int r = n % 3;

    if (r == 0)
        return fast_pow(3, q);
    else if (r == 1)
        return (fast_pow(3, q - 1) * 4) % MOD;
    else // r == 2
        return (fast_pow(3, q) * 2) % MOD;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        cout << findMaxProd(n) << '\n';
    }
    return 0;
}
