#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

bool check(vector<ll>& a, ll h) {
    ll n = a.size(), i = 0;
    while (i < n) {
        bool ok = (a[i] <= h);
        ll j = i;
        while (j + 1 < n && abs(a[j + 1] - a[j]) <= h) {
            if (a[j + 1] <= h) ok = true;
            j++;
        }

        if (!ok) return false;
        i = j + 1;
    }
    
    return true;
}

void solve() {
    ll n;
    cin >> n;
    // cerr << "Reading n = " << n << "\n"; 

    vector<ll> a(n);
    for (auto& x : a) cin >> x;

    ll l = 0, h = *max_element(a.begin(), a.end()), res = h;
    while (l <= h) {
        ll m = l + (h - l) / 2;
        if (check(a, m)) {
            res = m;
            h = m - 1;
        } 
        else l = m + 1;
    }

    static ll c = 1;
    cout << "Case #" << c++ << ": " << res << '\n';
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
