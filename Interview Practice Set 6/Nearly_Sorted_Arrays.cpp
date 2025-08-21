#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

void NearlySort(vector<int> &A, int k)
{
    // Complete the function
    int n = A.size();
    priority_queue<int, vector<int>, greater<int>> minHeap;
    vector<int> sortedArray;
    for (int i = 0; i < n; i++)
    {
        minHeap.push(A[i]);
        if (minHeap.size() >= k + 1)
        {
            sortedArray.push_back(minHeap.top());
            minHeap.pop();
        }
    }

    debug(minHeap);
    debug(sortedArray);

    
    while (!minHeap.empty())
    {
        sortedArray.push_back(minHeap.top());
        minHeap.pop();
    }

    debug(sortedArray);
    
    A = sortedArray;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, k;
    cin >> n >> k;

    vector<int> v(n);

    for (auto &i : v)
        cin >> i;

    NearlySort(v, k);

    for (int i = 0; i < n; i++)
        cout << v[i] << " ";

    cout << "\n";

    return 0;
}
