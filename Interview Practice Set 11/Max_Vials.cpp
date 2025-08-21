#include <bits/stdc++.h>
using namespace std;

int MaxVials(vector<pair<int, int>> &a, int m)
{
    // Sort by vials per box in descending order
    sort(a.begin(), a.end(), [](pair<int, int> &x, pair<int, int> &y)
         { return x.second > y.second; });

    int total = 0;

    for (auto &box : a)
    {
        int take = min(m, box.first); // How many boxes of this type we can take
        total += take * box.second;   // Add the vials
        m -= take;                    // Decrease capacity
        if (m == 0)
            break; // Truck is full
    }

    return total;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> a(n);

    for (int i = 0; i < n; i++)
    {
        cin >> a[i].first >> a[i].second;
    }

    cout << MaxVials(a, m) << '\n';
    return 0;
}
