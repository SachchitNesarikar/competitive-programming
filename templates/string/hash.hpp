struct StringHash {
    const ll mod1 = 1000000007;
    const ll mod2 = 1000000009;
    const ll b = 91138233;

    vector<ll> h1, h2, p1, p2;

    StringHash(string& s) {
        ll n = s.size();
        p1[0] = p2[0] = 1;

        for (ll i = 0; i < n; i++) {
            p1[i + 1] = p1[i] * b % mod1;
            p2[i + 1] = p2[i] * b % mod2;
            h1[i + 1] = (h1[i] * b + s[i]) % mod1;
            h2[i + 1] = (h2[i] * b + s[i]) % mod2;
        }
    }

    pair<ll,ll> get(ll l, ll r) {
        ll x1 = (h1[r] - h1[l] * p1[r-l] % mod1 + mod1) % mod1;
        ll x2 = (h2[r] - h2[l] * p2[r-l] % mod2 + mod2) % mod2;
        return {x1, x2};
    }
};
