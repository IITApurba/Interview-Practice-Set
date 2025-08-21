#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> pbds;

#define fastio() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

#define ll long long
#define int ll
typedef map<int, int> mpii;
typedef map<string, int> mpsi;
typedef map<char, int> mpci;
#define vi vector<int>
#define vvi vector<vi>
#define vpii vector<pair<int, int>>
#define vpci vector<pair<char, int>>
#define vpsi vector<pair<string, int>>
#define vst vector<string>
#define vch vector<char>
#define pb push_back
#define ppb pop_back
#define ff first
#define ss second
#define yes cout << "YES" << endl
#define no cout << "NO" << endl
#define PI 3.141592653589793238462
#define setbits __builtin_popcountll
#define issubstr(s1, s2) strstr(s1.c_str(), s2.c_str())
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define srt(x) sort(all(x))
#define rsrt(x) sort(rall(x))
#define lb(x, y) lower_bound(all(x), y) - (x).begin()
#define ub(x, y) upper_bound(all(x), y) - (x).begin()
#define fd(x, y) find(all(x), y)
#define endl '\n'
#define sume(v) accumulate(all(v), 0ll)
#define mule(v) accumulate(all(v), (int)1, multiplies<int>())
#define mine(v) *min_element(all(v))
#define maxe(v) *max_element(all(v))
#define unq(x) sort(all(x)), x.erase(unique(all(x)), x.end()), x.shrink_to_fit()
#define p(n) cout << n << endl
#define ins insert
#define ers erase

const int mod = 1e18;

template <typename T, typename S>
constexpr T ifloor(const T a, const S b) {
    return a / b - (a % b && (a ^ b) < 0);
}

template <typename T, typename S>
constexpr T iceil(const T a, const S b) {
    return ifloor(a + b - 1, b);
}

int dx1[8] = {1, 1, 0, -1, -1, -1, 0, 1};
int dy1[8] = {0, -1, -1, -1, 0, 1, 1, 1};

int dx2[8] = {2, 2, 1, -1, -2, -2, -1, 1};
int dy2[8] = {1, -1, -2, -2, -1, 1, 2, 2};

int bitmask;
bool isValid(int i, int j) {
    if (i >= 3 || j >= 3 || i < 0 || j < 0) {
        return false;
    }
    int curr = i * 3 + j;
    if ((bitmask >> curr) & 1) {
        return false;
    }
    return true;
}

int ans = 0;
void rec(int i, int j, int n) {
    if (n == 1) {
        ans++;
        return;
    }
    for (int k = 0; k < 8; k++) {
        int x = i + dx1[k];
        int y = j + dy1[k];
        int curr = i * 3 + j;
        int newCurr = x * 3 + y;
        if (isValid(x, y)) {
            bitmask |= (1 << curr);
            rec(x, y, n - 1);
            bitmask ^= (1 << curr);
        }
        // Jumping over the already selected cell
        else if ((x >= 0 && x < 3 && y >= 0 && y < 3) && ((bitmask >> newCurr) & 1)) {
            int nx = i + 2 * dx1[k];
            int ny = j + 2 * dy1[k];
            if (isValid(nx, ny)) {
                bitmask |= (1 << curr);
                rec(nx, ny, n - 1);
                bitmask ^= (1 << curr);
            }
        }
    }
    for (int k = 0; k < 8; k++) {
        int x = i + dx2[k];
        int y = j + dy2[k];
        if (isValid(x, y)) {
            int curr = i * 3 + j;
            bitmask |= (1 << curr);
            rec(x, y, n - 1);
            bitmask ^= (1 << curr);
        }
    }
}

void solve() {
    int n;
    cin >> n;
    ans = 0;
    bitmask = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            rec(i, j, n);
        }
    }
    p(ans);
}

int32_t main() {
    fastio();
    int tc = 1;
    // cin >> tc;
    while (tc--)
        solve();
    return 0;
}
