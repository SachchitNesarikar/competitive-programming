#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

void solve() {
    ll n, a, b;
    cin >> n >> a >> b;

    static ll cs = 1;
    cout << "Case #" << cs++ << ": ";
    for (ll i = 1; i < 2 * n; i++) cout << "1 ";
    cout << b << "\n";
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