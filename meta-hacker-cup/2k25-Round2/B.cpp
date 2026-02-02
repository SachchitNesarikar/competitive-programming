#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

bool ok(int d, const vector<ll>& f, const vector<ll>& pre, int S, const vector<ll>& cnt, const vector<ll>& sum, ll tot) {
    if (!d) return true;

    auto lim = [&](ll p) {
        if (p >= (int)cnt.size()) return tot;
        ll c = cnt[p-1], s = sum[p-1];
        return s + (S - c) * p;
    };

    ll u = 0, acc = 0;
    for (int i = 0; i < d; i++) {
        ll g = f[i], r = d - i;
        for (ll j = 1; j <= g; j++) {
            ll pos = u + j;
            ll need = acc + j * r;
            if (need > lim(pos)) return false;
        }
        u += g;
        acc += g * r;
    }
    return true;
}

void solve() {
    int n, m; 
    cin >> n >> m;

    vector<ll> A(n), B(m);
    for (ll &x : A) cin >> x;
    for (ll &x : B) cin >> x;

    unordered_map<ll,ll> mp;
    mp.reserve(n*2);
    for (ll x : A) mp[x]++;

    vector<pair<ll,ll>> v;
    v.reserve(mp.size());
    for (auto &p : mp) v.push_back(p);
    sort(v.begin(), v.end(), [&](auto &a, auto &b){ return a.first > b.first; });

    vector<ll> f;
    f.reserve(v.size());
    for (auto &p : v) f.push_back(p.second);

    int G = f.size();
    int D = min(G, m);

    vector<ll> pre(D+1), w(D+1);
    for (int i = 1; i <= D; i++) {
        pre[i] = pre[i-1] + f[i-1];
        w[i] = w[i-1] + f[i-1] * (i-1);
    }

    ll tot_req = pre[D], mx = 0;
    for (ll x : B) mx = max(mx, x);

    ll L = max(mx, tot_req) + 3;
    vector<ll> cnt(L), sum(L);

    ll tot = 0;
    for (ll x : B) {
        tot += x;
        if (x >= L-1) cnt[L-1]++; 
        else cnt[x]++;
    }

    ll c = 0, s = 0;
    for (int i = 0; i < L; i++) {
        c += cnt[i];
        s += cnt[i] * i;
        cnt[i] = c;
        sum[i] = s;
    }

    int lo = 0, hi = D;
    while (lo < hi) {
        int mid = (lo+hi+1)>>1;
        if (ok(mid, f, pre, m, cnt, sum, tot)) lo = mid;
        else hi = mid-1;
    }

    static ll cx = 1;
    cout << "Case #" << cx++ << ": " << pre[lo] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t; 
    cin >> t;
    while (t--) solve();
}
