vector<ll> combine(vector<ll>& a,vector<ll>& b, vector<ll>& x, ll mod) {
    ll k = x.size();
    vector<ll> res(2 * k);

    for (ll i = 0; i < k; i++) {
        for (ll j = 0; j < k; j++) {
            res[i + j] = (res[i + j] + a[i] * b[j]) % mod;
        }
    }

    for (ll i = 2 * k - 2; i >= k; i--) {
        for (ll j = 1; j <= k; j++) {
            res[i - j] = (res[i - j] + res[i] * x[j - 1]) % mod;
        }
    }

    return res;
}

ll kitamasa(vector<ll>& init, vector<ll>& x, ll n, ll mod) {
    ll k = x.size();
    if (n < (ll)init.size()) return init[n];

    vector<ll> pol(k), e(k);
    pol[0] = 1;
    e[1] = 1;

    while (n) {
        if (n & 1) pol = combine(pol, e, x, mod);
        e = combine(e, e, x, mod);
        n >>= 1;
    }

    ll res = 0;
    for (ll i = 0; i < k; i++) res = (res + pol[i] * init[i]) % mod;
    return res;
}
