#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

void solve() {
    ll n, m;
    cin >> n >> m;
    bool ok = false;

    if (n % 2 == 0) {
        ll x = (n + 2) / 2;
        if (x >= m) ok = true;
    }

    if (!ok) if (n >= m && n <= 2 * m - 3) ok = true;

    static ll c = 1;
    cout << "Case #" << c++ << ": " << (ok ? "YES" : "NO") << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t = 1;
    cin >> t;
    while (t--) solve();
}