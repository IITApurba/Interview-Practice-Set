#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

// Given an array A of size N, you have to find the longest sub-array of such that the sum of all elements in the sub-array is divisible by K.

int n, k;
int a[100005];

int prefixSum[100005];

void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    unordered_map<int, int> first_occurrence;
    first_occurrence[0] = -1;

    int max_len = 0, prefix_sum = 0;

    for (int i = 0; i < n; ++i)
    {
        prefix_sum += a[i];
        int mod = ((prefix_sum % k) + k) % k;

        if (first_occurrence.count(mod))
        {
            max_len = max(max_len, i - first_occurrence[mod]);
        }
        else
        {
            first_occurrence[mod] = i;
        }
    }

    cout << max_len << '\n';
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