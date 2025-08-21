
#include <bits/stdc++.h>
using namespace std;

#define endl '\n'

int dp[1002][1002], choice[1002][1002];
string result;

int rec(int i, int j, const string &s1, const string &s2)
{
    if (i == s1.length())
        return dp[i][j] = s2.length() - j;
    if (j == s2.length())
        return dp[i][j] = s1.length() - i;

    if (dp[i][j] != -1)
        return dp[i][j];

    int ans = INT_MAX;

    if (s1[i] == s2[j])
    {
        int res = 1 + rec(i + 1, j + 1, s1, s2);
        if (res < ans)
        {
            ans = res;
            choice[i][j] = 1;
        }
    }

    int res2 = 1 + rec(i + 1, j, s1, s2);
    if (res2 < ans)
    {
        ans = res2;
        choice[i][j] = 2;
    }

    int res3 = 1 + rec(i, j + 1, s1, s2);
    if (res3 < ans)
    {
        ans = res3;
        choice[i][j] = 3;
    }

    return dp[i][j] = ans;
}

void buildSequence(int i, int j, const string &s1, const string &s2)
{
    if (i == (int)s1.length())
    {
        result += s2.substr(j);
        return;
    }
    if (j == (int)s2.length())
    {
        result += s1.substr(i);
        return;
    }

    if (choice[i][j] == 1)
    {
        result += s1[i];
        buildSequence(i + 1, j + 1, s1, s2);
    }
    else if (choice[i][j] == 2)
    {
        result += s1[i];
        buildSequence(i + 1, j, s1, s2);
    }
    else
    {
        result += s2[j];
        buildSequence(i, j + 1, s1, s2);
    }
}

string ShortestCommonSupersequence(string &str1, string &str2)
{
    int n = str1.length();
    int m = str2.length();

    memset(dp, -1, sizeof(dp));
    memset(choice, 0, sizeof(choice));
    result.clear();

    rec(0, 0, str1, str2);           // Fill dp and choice
    buildSequence(0, 0, str1, str2); // Reconstruct

    return result;
}

void checker()
{
    string x, y;
    cin >> x >> y;
    auto s = ShortestCommonSupersequence(x, y);
    cout << s.size() << endl;
    bool f = 1;
    int i = 0, j = 0;
    while (i < x.size() && j < s.size())
    {
        if (x[i] == s[j])
            i++, j++;
        else
            j++;
    }
    if (i != x.size())
        f = 0;
    i = 0, j = 0;
    while (i < y.size() && j < s.size())
    {
        if (y[i] == s[j])
            i++, j++;
        else
            j++;
    }
    if (i != y.size())
        f = 0;
    cout << f << endl;
}
int main()
{
    ios_base ::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

#ifdef Mastermind_
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    int t = 1;
    // int i = 1;
    cin >> t;
    while (t--)
    {
        // cout << "Case #" << i << ": ";
        checker();
        // i++;
    }
    return 0;
}
