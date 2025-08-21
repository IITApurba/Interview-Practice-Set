
#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

vector<int> temp;
vector<vector<int>> ans;

void rec(int start, int k, int n)
{
    if (k == 0 && n == 0)
    {
        ans.push_back(temp);
        return;
    }
    if (k < 0 || n < 0)
        return;
    for (int i = start; i <= 9; i++)
    {
        temp.push_back(i);
        rec(i + 1, k - 1, n - i);
        temp.pop_back();
    }
};

vector<vector<int>> combinationSum(int k, int n)
{
    // write code here.

    rec(1, k, n);

    return ans;
}

void checker()
{                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
    int k, n;
    cin >> k >> n;
    vector<int> t;
    auto v = combinationSum(k, n);

    for (auto &x : v)
    {
        sort(x.begin(), x.end());
    }
    sort(v.begin(), v.end());
    for (auto x : v)
    {
        for (auto y : x)
            cout << y << " ";
        cout << endl;
    }
}
int main()
{
    ios_base ::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int t = 1;
    // int i = 1;
    // cin >> t;
    while (t--)
    {
        // cout << "Case #" << i << ": ";
        checker();
        // i++;
    }
    return 0;
}
