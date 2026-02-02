struct GT {
    ll n;
    vector<vector<ll>> adj;
    vector<ll> par, dep, vis;
    vector<ll> tin, tout, subT;
    ll t = 0;

    vector<ll> col;
    bool cyc = false;
    bool cyc_un = false;

    GT(ll n) : n(n) {
        adj.assign(n, {});
        par.assign(n, -1);
        dep.assign(n, 0);
        vis.assign(n, 0);
        tin.assign(n, 0);
        tout.assign(n, 0);
        subT.assign(n, 0);
        col.assign(n, 0);
    }

    void add_edge(ll u, ll v, bool dir = false) {
        adj[u].push_back(v);
        if (!dir) adj[v].push_back(u);
    }

    void dfs(ll u, bool dir = false) {
        vis[u] = 1;
        col[u] = 1;
        tin[u] = t++;
        subT[u] = 1;

        for (ll v : adj[u]) {
            if (!vis[v]) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                dfs(v, dir);
                subT[u] += subT[v];
            } 
            
            else {
                if (dir) {
                    if (col[v] == 1) {
                        cyc = true;
                    }
                } 
                
                else {
                    if (v != par[u]) {
                        cyc_un = true;
                    }
                }
            }
        }

        tout[u] = ++t;
        col[u] = 2;
    }

    void bfs(ll src) {
        queue<ll> q;
        q.push(src);
        vis[src] = 1;
        par[src] = -1;
        dep[src] = 0;

        while (!q.empty()) {
            ll u = q.front(); q.pop();
            for (ll v : adj[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    par[v] = u;
                    dep[v] = dep[u] + 1;
                    q.push(v);
                }
            }
        }
    }

    void reset() {
        fill(vis.begin(), vis.end(), 0);
        fill(col.begin(), col.end(), 0);
        fill(par.begin(), par.end(), -1);
        fill(dep.begin(), dep.end(), 0);
        fill(subT.begin(), subT.end(), 0);
        t = 0;
        cyc = false;
        cyc_un = false;
    }
};
