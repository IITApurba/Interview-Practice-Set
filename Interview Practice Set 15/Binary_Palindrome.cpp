#include <bits/stdc++.h>
using namespace std;
#define int long long

// Helper to reverse bits in the lower 'len' bits of num
int reverseBits(int num, int len)
{
    int rev = 0;
    for (int i = 0; i < len; i++)
    {
        rev <<= 1;
        rev |= (num >> i) & 1;
    }
    return rev;
}

// Generate the nth binary palindrome
int getNthBinaryPalindrome(int n)
{
    int len = 1;
    int count = 1;

    // Step 1: Find the length of the binary palindrome that includes the nth number
    while (true)
    {
        int k = (len + 1) / 2;
        int total = 1LL << (k - 1); // 2^(k-1)

        if (n <= count + total - 1)
            break;

        count += total;
        len++;
    }

    int k = (len + 1) / 2;
    int offset = n - count; // 0-based index within this length
    int prefix = (1LL << (k - 1)) | offset;

    int result;
    if (len % 2 == 0)
    {
        // even length: mirror all k bits
        int rev = reverseBits(prefix, k);
        result = (prefix << k) | rev;
    }
    else
    {
        // odd length: mirror top k-1 bits
        int rev = reverseBits(prefix >> 1, k - 1);
        result = (prefix << (k - 1)) | rev;
    }

    return result;
}

void solve()
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        cout << getNthBinaryPalindrome(n) << '\n';
    }
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
