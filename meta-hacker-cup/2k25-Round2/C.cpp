#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

void solve() {
    ll n, k, m;
    cin >> n >> k >> m;
    vector<vector<ll>> r(m);
    vector<vector<pair<ll, ll>>> c(n + 1);
    for (ll i = 0; i < m; i++) {
        ll x;
        cin >> x;
        r[i].resize(x);
        for (ll j = 0; j < x; j++) {
            cin >> r[i][j];
            c[r[i][j]].push_back({i, j});
        }
    }
    vector< set<ll> > rem(m);
    for (ll i = 0; i < m; i++) {
        for (ll j = 0; j < (ll)r[i].size(); j++) rem[i].insert(j);
    }

    vector<ll> d(n + 1, -1);
    d[1] = 0;
    queue<ll> q;
    q.push(1);
    
    while (!q.empty()) {
        ll curr = q.front(); q.pop();
        ll dist = d[curr];
        for (auto& x : c[curr]) {
            ll idx = x.first, pidx = x.second;

            // for (ll j = 1; j <= k; j++) {
            //     if (pidx + j < r[idx].size()) {
            //         ll nxt = r[idx][pidx + j];
            //         if (d[nxt] == -1) {
            //             d[nxt] = dist + 1;
            //             q.push(nxt);
            //         }
            //     }
            // }

            auto it = rem[idx].lower_bound(pidx + 1);
            while (it != rem[idx].end() && *it <= pidx + k) {
                ll pos = *it;
                ll nxt = r[idx][pos];
                it = rem[idx].erase(it);
                if (d[nxt] == -1) {
                    d[nxt] = dist + 1;
                    q.push(nxt);
                }
            }
        }
    }

    ll s = 0;
    for (ll i = 1; i <= n; i++) s += (d[i] == -1 ? -i : d[i] * i);

    static ll cnt = 1;
    cout << "Case #" << cnt++ << ": " << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("iiinput.txt", "r", stdin);
    freopen("oooutput.txt", "w", stdout);

    int t = 1;
    cin >> t;
    while (t--) solve();
}

// rep scan the nxt K stops causing TLE, mark route posn processed (per-route set).