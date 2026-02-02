#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

void solve() {
    ll n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;

    ll maxm = 0;
    for (ll i = 0; i < n - 1; i++) maxm = max(maxm, abs(a[i] - a[i + 1]));

    static ll c = 1;
    cout << "Case #" << c++ << ": " << maxm << '\n';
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