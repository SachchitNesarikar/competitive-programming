template<typename T>
struct SegTree {
    ll n;
    vector<T> st;
    T NEUTRAL;

    SegTree(ll n, T neutral) : n(n), NEUTRAL(neutral) { st.assign(4 * n, NEUTRAL); }

    T mrg(T a, T b) { return a + b; }

    void build(const vector<T>& a, ll v, ll l, ll r) {
        if (l == r) st[v] = a[l];
        else {
            ll m = l + (r - l) >> 1;
            build(a, v << 1, l, m);
            build(a, v << 1 | 1, m + 1, r);
            st[v] = mrg(st[v << 1], st[v << 1 | 1]);
        }
    }

    void upd(ll v, ll l, ll r, ll pos, T val) {
        if (l == r) st[v] = val;
        else {
            ll m = l + (r - l) >> 1;
            if (pos <= m) upd(v<<1, l, m, pos, val);
            else upd(v << 1 | 1, m + 1, r, pos, val);
            st[v] = mrg(st[v << 1], st[v << 1 | 1]);
        }
    }

    T qry(ll v, ll l, ll r, ll ql, ll qr) {
        if (ql > r || qr < l) return NEUTRAL;
        if (ql <= l && r <= qr) return st[v];
        ll m = l + (r - l) >> 1;

        return mrg(
            qry(v << 1, l, m, ql, qr),
            qry(v << 1 | 1, m + 1, r, ql, qr)
        );
    }
};
