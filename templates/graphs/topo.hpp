struct TopoSort {
    ll n;
    vector<vector<ll>> adj;
    vector<ll> indeg;
    vector<ll> tdfs;
    vector<ll> tkahn;
    bool cyc = false;

    TopoSort(ll n) : n(n) {
        adj.assign(n, {});
        indeg.assign(n, 0);
    }

    void add_edge(ll u, ll v) {
        adj[u].push_back(v);
        indeg[v]++;
    }

    vector<ll> col;
    void dfs(ll u) {
        col[u] = 1;
        for (ll v : adj[u]) {
            if (col[v] == 0) dfs(v);
            else if (col[v] == 1) cyc = true;
        }
        col[u] = 2;
        tdfs.push_back(u);
    }

    bool topo_dfs() {
        col.assign(n, 0);
        tdfs.clear();
        cyc = false;
        for (ll i = 0; i < n; i++) if (col[i] == 0) dfs(i);

        reverse(tdfs.begin(), tdfs.end());
        return !cyc;
    }

    bool kahn() {
        tkahn.clear();
        queue<ll> q;

        vector<ll> curr = indeg;

        for (ll i = 0; i < n; i++) {
            if (curr[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            ll u = q.front(); q.pop();
            tkahn.push_back(u);
            for (ll v : adj[u]) {
                if (--curr[v] == 0)
                    q.push(v);
            }
        }

        return (ll)tkahn.size() == n;
    }

    // ---------- Lexicographically smallest topo ----------
    bool run_lexi_topo() {
        tkahn.clear();
        priority_queue<ll, vector<ll>, greater<ll>> pq;

        vector<ll> curr = indeg;

        for (ll i = 0; i < n; i++) if (curr[i] == 0) pq.push(i);
        
        while (!pq.empty()) {
            ll u = pq.top(); pq.pop();
            tkahn.push_back(u);
            for (ll v : adj[u]) if (--curr[v] == 0) pq.push(v);
        }

        return (ll)tkahn.size() == n;
    }
};