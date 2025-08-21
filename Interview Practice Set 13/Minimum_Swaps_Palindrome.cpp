#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

int minSwapsToPalindrome(string s)
{
    int n = s.size();
    unordered_map<char, int> freq;

    // Step 1: Check if a palindrome is possible
    for (char c : s)
    {
        freq[c]++;
    }

    int oddCount = 0;
    for (auto &entry : freq)
    {
        if (entry.second % 2 != 0)
        {
            oddCount++;
        }
    }

    if (oddCount > 1)
        return -1;

    // Step 2: Use two pointers to swap toward palindrome
    int swaps = 0;
    int left = 0, right = n - 1;

    while (left < right)
    {
        if (s[left] == s[right])
        {
            left++;
            right--;
        }
        else
        {
            int k = right;
            while (k > left && s[k] != s[left])
            {
                k--;
            }

            if (k == left)
            {
                // No matching char found, do one swap to move s[left] inward
                swap(s[left], s[left + 1]);
                swaps++;
            }
            else
            {
                // Bring the matching character to position 'right'
                while (k < right)
                {
                    swap(s[k], s[k + 1]);
                    swaps++;
                    k++;
                }
                left++;
                right--;
            }
        }
    }

    return swaps;
}

void solve()
{
    string s;
    cin >> s;

    int result = minSwapsToPalindrome(s);
    cout << result << endl;
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    cin >> t;

    while (t--)
        solve();

    return 0;
}