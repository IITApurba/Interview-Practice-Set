
#include <bits/stdc++.h>
using namespace std;

int SuperFrequentElement(vector<int> &v)
{
    unordered_map<int, int> freq;
    for (auto &i : v)
        freq[i]++;

    int ans = -1;

    for (auto x : freq)
    {

        if (x.second > v.size() / 2)
        {
            ans = x.first;
        }
    }

    return ans;
}

int main()
{
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL);
    cout.tie(NULL);
    int n;
    cin >> n;
    vector<int> v(n);
    for (auto &i : v)
        cin >> i;

    cout << SuperFrequentElement(v) << "\n";
}
