struct Kosaraju {
    ll n;
    vector<vector<ll>> adj, nadj;
    vector<ll> comp;      
    vector<ll> ord; 
    vector<bool> vis;
    ll comps;

    Kosaraju(ll n) : n(n) {
        adj.assign(n, {});
        nadj.assign(n, {});
        comp.assign(n, -1);
        vis.assign(n, false);
        comps = 0;
    }

    void add_edge(ll u, ll v) {
        adj[u].push_back(v);
        nadj[v].push_back(u);
    }

    void dfs1(ll v) {
        vis[v] = true;
        for (ll to : adj[v]) if (!vis[to]) dfs1(to);
        ord.push_back(v);
    }

    void dfs2(ll v) {
        comp[v] = comps;
        for (ll to : nadj[v]) if (comp[to] == -1) dfs2(to);
    }

    void build() {
        for (ll i = 0; i < n; i++) if (!vis[i]) dfs1(i);
        reverse(ord.begin(), ord.end());
        for (ll v : ord) {
            if (comp[v] == -1) {
                dfs2(v);
                comps++;
            }
        }
    }
};

struct Tarjan {
    ll n, t, comps;
    vector<vector<ll>> adj;
    vector<ll> tin, l, comp;
    vector<bool> istck;
    stack<ll> st;

    Tarjan(ll n) : n(n) {
        adj.assign(n, {});
        tin.assign(n, -1);
        l.assign(n, 0);
        comp.assign(n, -1);
        istck.assign(n, false);
        t = 0;
        comps = 0;
    }

    void add_edge(ll u, ll v) {
        adj[u].push_back(v);
    }

    void dfs(ll v) {
        tin[v] = l[v] = t++;
        st.push(v);
        istck[v] = true;

        for (ll to : adj[v]) {
            if (tin[to] == -1) {
                dfs(to);
                l[v] = min(l[v], l[to]);
            } 
            
            else if (istck[to]) l[v] = min(l[v], tin[to]);
        }

        if (l[v] == tin[v]) {
            while (true) {
                ll u = st.top(); st.pop();
                istck[u] = false;
                comp[u] = comps;
                if (u == v) break;
            }
            comps++;
        }
    }

    void build() { for (ll i = 0; i < n; i++) if (tin[i] == -1) dfs(i); }
};

