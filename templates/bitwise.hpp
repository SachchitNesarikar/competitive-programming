bool bit(ll x, ll k) { return (x >> k) & 1ll; }

ll set_bit(ll x, ll k) { return x | (1ll << k); }

ll clr(ll x, ll k) { return x & ~(1ll << k); }

ll togg(ll x, ll k) { return x ^ (1ll << k); }

ll lbit(ll x) { return x & -x; }

ll popcount(ll x) { return __builtin_popcountll(x); }

ll msb(ll x) {
    if (x == 0) return -1;
    return 63 - __builtin_clzll(x);
}

for (ll s = mask; s; s = (s - 1) & mask) {
    // s is a subset
}

for (ll s = mask; s < (1ll << N); s = (s + 1) | mask) {
    // s is a superset
}

ll gray(ll x) { return x ^ (x >> 1); }

ll inv_gray(ll g) {
    ll x = 0;
    for (; g; g >>= 1) x ^= g;
    return x;
}

vector<ll> gen_gray_code(ll n) {
    vector<ll> res;
    for (ll i = 0; i < (1ll << n); i++) {
        res.push_back(gray(i));
    }
    return res;
}

ll count_bits_in_range(ll x, ll l, ll r) {
    ll xr = (1ll << (r + 1)) - 1;
    ll xl = (1ll << l) - 1;
    ll xd = x & xr;
    return popcount(xd) - popcount(x & xl);
}

ll hpow2(ll x) {
    if (x == 0) return 0;
    return 1ll << msb(x);
}

bool is_pow2(ll x) {
    return x && (x & (x - 1)) == 0;
}

ll next_pow2(ll x) {
    if (x <= 1) return 1;
    return 1ll << (64 - __builtin_clzll(x - 1));
}

ll prev_pow2(ll x) {
    if (x <= 1) return 0;
    return 1ll << (63 - __builtin_clzll(x));
}

void fzt_or(vector<ll>& a) {
    ll n = a.size();
    for (ll len = 1; len < n; len <<= 1) {
        for (ll i = 0; i < n; i += 2 * len) {
            for (ll j = 0; j < len; j++) {
                a[i + j + len] += a[i + j];
            }
        }
    }
}

void fmt_or(vector<ll>& a) {
    ll n = a.size();
    for (ll len = 1; len < n; len <<= 1) {
        for (ll i = 0; i < n; i += 2 * len) {
            for (ll j = 0; j < len; j++) {
                a[i + j + len] -= a[i + j];
            }
        }
    }
}

void fmt_and(vector<ll>& a) {
    ll n = a.size();
    for (ll len = 1; len < n; len <<= 1) {
        for (ll i = 0; i < n; i += 2 * len) {
            for (ll j = 0; j < len; j++) {
                a[i + j] -= a[i + j + len];
            }
        }
    }
}

void fzt_and(vector<ll>& a) {
    ll n = a.size();
    for (ll len = 1; len < n; len <<= 1) {
        for (ll i = 0; i < n; i += 2 * len) {
            for (ll j = 0; j < len; j++) {
                a[i + j] += a[i + j + len];
            }
        }
    }
}

void fzt_xor(vector<ll>& a) {
    ll n = a.size();
    for (ll len = 1; len < n; len <<= 1) {
        for (ll i = 0; i < n; i += 2 * len) {
            for (ll j = 0; j < len; j++) {
                ll u = a[i + j];
                ll v = a[i + j + len];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
}

void fmt_xor(vector<ll>& a) {
    ll n = a.size();
    for (ll len = 1; len < n; len <<= 1) {
        for (ll i = 0; i < n; i += 2 * len) {
            for (ll j = 0; j < len; j++) {
                ll u = a[i + j];
                ll v = a[i + j + len];
                a[i + j] = (u + v) / 2;
                a[i + j + len] = (u - v) / 2;
            }
        }
    }
}

void zeta_transform(vector<ll>& a, bool is_or) {
    if (is_or) fzt_or(a);
    else fzt_and(a);
}

void mobius_transform(vector<ll>& a, bool is_or) {
    if (is_or) fmt_or(a);
    else fmt_and(a);
}

void fwht(vector<ll>& a, bool inv) {
    if (!inv) fzt_xor(a);
    else fmt_xor(a);
}
