struct SAT {
    ll n;
    vector<vector<ll>> adj;
    vector<ll> comp, ord;
    vector<bool> vis, ass;

    SAT(ll n) : n(n) {
        adj.assign(2 * n, {});
        vis.assign(2 * n, false);
        comp.assign(2 * n, -1);
        ass.assign(n, false);
    }

    ll var(ll x, bool val) { return 2 * x ^ (!val); }

    void add_imp(ll u, ll v) { adj[u].push_back(v); }

    void add_or(ll x, bool xv, ll y, bool yv) {
        add_imp(var(x, !xv), var(y, yv));
        add_imp(var(y, !yv), var(x, xv));
    }

    void dfs1(ll v) {
        vis[v] = true;
        for (ll to : adj[v]) if (!vis[to]) dfs1(to);
        ord.push_back(v);
    }

    void dfs2(ll v, ll c, vector<vector<ll>>& nadj) {
        comp[v] = c;
        for (ll to : nadj[v]) if (comp[to] == -1) dfs2(to, c, nadj);
    }

    bool solve() {
        for (ll i = 0; i < 2*n; i++) if (!vis[i]) dfs1(i);

        vector<vector<ll>> nadj(2 * n);
        for (ll u = 0; u < 2 * n; u++) for (ll v : adj[u]) nadj[v].push_back(u);

        ll j = 0;
        for (ll i = 2 * n - 1; i >= 0; i--) {
            ll v = ord[i];
            if (comp[v] == -1) dfs2(v, j++, nadj);
        }

        for (ll i = 0; i < n; i++) {
            if (comp[2 * i] == comp[2 * i + 1]) return false;
            ass[i] = comp[2 * i] > comp[2 * i + 1];
        }
        
        return true;
    }
};
