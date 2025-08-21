#include <bits/stdc++.h>
using namespace std;

int FindRepeated(vector<int> &a)
{
    // Complete the function
    int ans = 0;
    int n = a.size();

    for (int i = 1; i < n; i++)
    {
        ans = ans ^ i;
    }

    for (int i = 0; i < n; i++)
    {
        ans = ans ^ a[i];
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

    vector<int> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    cout << FindRepeated(a) << "\n";
}