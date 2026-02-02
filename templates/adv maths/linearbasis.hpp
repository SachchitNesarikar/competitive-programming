struct LinearBasis {
    ll LOG = 62; 
    ll bs[LOG + 1];
    int sz;

    LinearBasis() {
        memset(bs, 0, sizeof(bs));
        sz = 0;
    }

    void insert(ll x) {
        for (int i = LOG; i >= 0; i--) {
            if (!(x & (1LL << i))) continue;
            if (!bs[i]) {
                bs[i] = x;
                sz++;
                return;
            }
            x ^= bs[i];
        }
    }

    bool ok(ll x) {
        for (ll i = LOG; i >= 0; i--) {
            if (!(x & (1LL << i))) continue;
            if (!bs[i]) return false;
            x ^= bs[i];
        }
        return true;
    }

    ll gmax() {
        ll res = 0;
        for (ll i = LOG; i >= 0; i--) {
            res = max(res, res ^ bs[i]);
        }
        return res;
    }

    int rank() {
        return sz;
    }
};
