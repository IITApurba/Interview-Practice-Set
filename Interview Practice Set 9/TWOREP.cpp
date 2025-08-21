
#include <bits/stdc++.h>
using namespace std;

vector<int> FindRepeated(vector<int> &a)
{
    // Complete the function
    int n = a.size();

    int xor_all = 0;
    for (int i = 0; i < n; i++)
        xor_all ^= a[i];

    int set_bit = xor_all & ~(xor_all - 1); // Get the rightmost set bit
    int x = 0, y = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] & set_bit)
            x ^= a[i]; // First group
        else
            y ^= a[i]; // Second group
    }

    if (x > y)
        swap(x, y);

    vector<int> ans;
    ans.push_back(x);
    ans.push_back(y);

    return ans;
}

int main()
{
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    cin >> n;

    vector<int> a(2 * n + 2);

    for (int i = 0; i < 2 * n + 2; i++)
        cin >> a[i];

    vector<int> ans = FindRepeated(a);
    cout << ans[0] << " " << ans[1] << "\n";
}
