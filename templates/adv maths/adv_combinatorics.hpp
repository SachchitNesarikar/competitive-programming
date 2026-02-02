ll egcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    ll x1, y1;
    ll g = egcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

ll mod_inv(ll a, ll m) {
    ll x, y, g = egcd(a, m, x, y);
    x %= m;
    if (x < 0) x += m;
    return x;
}

ll mod_norm(ll x, ll m) {
    x %= m;
    if (x < 0) x += m;
    return x;
}

struct CombPrime {
    ll n;
    ll mod;
    vector<ll> fact, ifact;

    CombPrime(ll n, ll m) : n(n), mod(m) {
        fact[0] = 1;
        for (ll i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % mod;

        ifact[n] = mod_inv(fact[n], mod);
        for (ll i = n; i > 0; i--) ifact[i - 1] = ifact[i] * i % mod;
    }

    ll nCk(ll n, ll k) {
        if (k < 0 || k > n) return 0;
        return fact[n] * ifact[k] % mod * ifact[n - k] % mod;
    }
};

ll nCk_lucas(ll n, ll k, ll p, CombPrime& C) {
    if (k < 0 || k > n) return 0;

    ll res = 1;
    while (n > 0 || k > 0) {
        ll ni = n % p, ki = k % p;
        if (ki > ni) return 0;
        res = res * C.nCk(ni, ki) % p;
        n /= p; k /= p;
    }

    return res;
}

ll cntP(ll n, ll p) {
    ll cnt = 0;
    while (n) {
        n /= p;
        cnt += n;
    }
    return cnt;
}

ll p_q(ll n, ll p, ll pk, vector<ll>& fact) {
    if (n == 0) return 1;
    ll res = pow(fact[pk], n / pk, pk);
    res = res * fact[n % pk] % pk;
    return res * p_q(n / p, p, pk, fact) % pk;
}

ll nCk_prime(ll n, ll k, ll p, ll q) {
    if (k < 0 || k > n) return 0;

    ll pk = 1;
    for (ll i = 0; i < q; i++) pk *= p;

    vector<ll> fact(pk + 1);
    fact[0] = 1;
    for (ll i = 1; i <= pk; i++) {
        fact[i] = fact[i - 1];
        if (i % p != 0) fact[i] = fact[i] * i % pk;
    }

    ll e = cntP(n, p) - cntP(k, p) - cntP(n - k, p);
    if (e >= q) return 0;

    ll a = p_q(n, p, pk, fact), b = p_q(k, p, pk, fact), c = p_q(n - k, p, pk, fact);
    ll res = a * mod_inv(b, pk) % pk * mod_inv(c, pk) % pk;
    res = res * pow(p, e, pk) % pk;
    return res;
}

pair<ll,ll> crt_merge(ll a1, ll m1, ll a2, ll m2) {
    ll x, y;
    ll g = egcd(m1, m2, x, y);
    if ((a2 - a1) % g != 0)
        return {0, -1};

    ll lcm = m1 / g * m2;
    ll t = mod_norm((a2 - a1) / g, m2 / g);
    ll inv = mod_norm(x, m2 / g);
    ll k = (iBIG)t * inv % (m2 / g);
    ll res = mod_norm(a1 + (iBIG)m1 * k, lcm);
    return {res, lcm};
}

ll nCk_comp(ll n, ll k, ll mod) {
    if (k < 0 || k > n) return 0;

    ll m = mod;
    vector<pair<ll,ll>> prt;

    for (ll p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            ll cnt = 0;
            ll pk = 1;
            while (m % p == 0) {
                m /= p;
                pk *= p;
                cnt++;
            }
            prt.push_back({p, pk});
        }
    }

    if (m > 1) prt.push_back({m, m});

    ll c1 = 0, c2 = 1;
    for (auto [p, pk] : prt) {
        ll q = 0;
        ll tmp = pk;
        while (tmp % p == 0) {
            tmp /= p;
            q++;
        }

        ll v = nCk_prime(n, k, p, q);
        auto mrg = crt_merge(c1, c2, v, pk);
        if (mrg.second == -1) return 0;
        c1 = mrg.first;
        c2 = mrg.second;
    }

    return c1;
}
