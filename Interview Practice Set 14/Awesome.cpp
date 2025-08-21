#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

string s;
vector<int> first_mask_seen; // first index where a mask is seen
int n;

// Recursive function to explore all indices
void rec(int i, int mask, int &ans)
{
    if (i == n)
        return;

    // Step 1: toggle bit for digit s[i]
    int d = s[i] - '0';
    mask ^= (1 << d);

    // Step 2: Case A - All counts even (mask already seen)
    if (first_mask_seen[mask] != n)
        ans = max(ans, i - first_mask_seen[mask]);

    // Step 3: Case B - Exactly one odd count allowed
    for (int b = 0; b < 10; b++)
    {
        int m2 = mask ^ (1 << b);
        if (first_mask_seen[m2] != n)
            ans = max(ans, i - first_mask_seen[m2]);
    }

    // Step 4: Set first occurrence of this mask if not already set
    if (first_mask_seen[mask] == n)
        first_mask_seen[mask] = i;

    // Step 5: Recursive call to next index
    rec(i + 1, mask, ans);
}

void solve()
{
    cin >> s;
    n = s.size();

    // Step 0: Initialize mask record
    first_mask_seen.assign(1 << 10, n); // 1024 possible masks
    first_mask_seen[0] = -1;            // empty prefix has all even counts

    int ans = 1; // Minimum awesome length is 1 (single character)

    rec(0, 0, ans); // Start recursion from index 0 with mask 0

    cout << ans << "\n";
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    
    while (t--)
        solve();

    return 0;
}
