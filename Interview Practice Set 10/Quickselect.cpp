
#include <bits/stdc++.h>

using namespace std;

int quickselect(vector<int> A, int k)
{
    // Complete the function
    sort(A.begin(), A.end());
    k--;
    return A[k];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, k;
    cin >> n >> k;

    vector<int> A;

    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        A.push_back(x);
    }

    cout << quickselect(A, k) << "\n";

    return 0;
}
