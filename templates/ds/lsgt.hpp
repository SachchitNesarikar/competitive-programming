struct LazySegTree {
    ll n;
    vector<ll> st, lzy;

    LazySegTree(ll n) : n(n) {
        st.assign(4*n, 0);
        lzy.assign(4*n, 0);
    }

    void push(ll v, ll l, ll r) {
        if (lzy[v] != 0) {
            st[v] += (r - l + 1) * lzy[v];
            if (l != r) {
                lzy[v << 1] += lzy[v];
                lzy[v << 1 | 1] += lzy[v];
            }
            lzy[v] = 0;
        }
    }

    void upd(ll v, ll l, ll r, ll ql, ll qr, ll val) {
        push(v, l, r);
        if (ql > r || qr < l) return;

        if (ql <= l && r <= qr) {
            lzy[v] += val;
            push(v, l, r);
            re
            turn;
        }
        ll m = l + (r - l) >> 1;
        upd(v << 1, l, m, ql, qr, val);
        upd(v << 1 | 1, m + 1, r, ql, qr, val);
        st[v] = st[v << 1] + st[v << 1 | 1];
    }

    ll qry(ll v, ll l, ll r, ll ql, ll qr) {
        push(v, l, r);
        if (ql > r || qr < l) return 0;
        if (ql <= l && r <= qr) return st[v];
        ll m = l + (r - l) >> 1;
        return qry(v << 1, l, m, ql, qr) + qry(v << 1 | 1, m + 1, r, ql, qr);
    }
};
