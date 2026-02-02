const ll G = 3;

namespace NTT {
    ll power(ll a, ll e) {
        ll r = 1;
        while (e) {
            if (e & 1) r = r * a % mod;
            a = a * a % mod;
            e >>= 1;
        }
        return r;
    }

    void ntt(vector<ll>& a, bool inv) {
        ll n = a.size();
        vector<ll> rev;
        vector<ll> rts{0, 1};

        if ((ll)rev.size() != n) {
            ll k = __builtin_ctz(n);
            rev.assign(n, 0);
            for (ll i = 0; i < n; i++) rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
        }

        if ((ll)rts.size() < n) {
            ll k = __builtin_ctz(rts.size());
            while ((1 << k) < n) {
                ll e = power(G, (mod - 1) >> (k + 1));
                for (ll i = 1 << (k - 1); i < (1 << k); i++) {
                    rts[2 * i] = rts[i];
                    rts[2 * i + 1] = rts[i] * e % mod;
                }
                k++;
            }
        }

        for (ll i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);

        for (ll len = 1; len < n; len <<= 1) {
            for (ll i = 0; i < n; i += 2 * len) {
                for (ll j = 0; j < len; j++) {
                    ll u = a[i + j];
                    ll v = a[i + j + len] * rts[len + j] % mod;
                    a[i + j] = (u + v) % mod;
                    a[i + j + len] = (u - v + mod) % mod;
                }
            }
        }

        if (inv) {
            reverse(a.begin() + 1, a.end());
            ll inv_n = power(n, mod - 2);
            for (ll &x : a) x = x * inv_n % mod;
        }
    }

    vector<ll> mult(vector<ll> a, vector<ll> b) {
        if (a.empty() || b.empty()) return {};

        ll n = 1;
        while (n < (ll)a.size() + (ll)b.size() - 1) n <<= 1;

        ntt(a, false);
        ntt(b, false);

        for (ll i = 0; i < n; i++) a[i] = a[i] * b[i] % mod;
        ntt(a, true);
        return a;
    }
}
