
#include <bits/stdc++.h>
using namespace std;

void solve(vector<int> &v)
{
    // Complete the function
    // next_permutation(v.begin(), v.end());

    // sort(v.begin(), v.end());
    int n = v.size();
    int i = n - 2;
    while (i >= 0 && v[i] >= v[i + 1])
        i--;
    if (i >= 0)
    {
        int j = n - 1;
        while (j > i && v[j] <= v[i])
            j--;
        swap(v[i], v[j]);
        reverse(v.begin() + i + 1, v.end());
    }
    else
    {
        reverse(v.begin(), v.end());
    }
}

int main()
{
    int n;
    cin >> n;
    vector<int> v(n);
    for (auto &i : v)
        cin >> i;

    solve(v);

    for (auto i : v)
        cout << i << " ";
    cout << "\n";
}
