template<typename T, typename W>
pair<bool, W> kruskal_mst(vector<tuple<W, T, T>>& edges, DSU<T>& dsu, vector<tuple<T, T, W>>* edg = nullptr) {
    sort(edges.begin(), edges.end(), [](auto& a, auto& b) { return get<0>(a) < get<0>(b); });

    W cst = 0;
    ll vis = 0;

    for (auto& [w, u, v] : edges) {
        if (!dsu.same(u, v)) {
            dsu.union_rank(u, v);
            cst += w;
            vis++;
            if (edg) edg->push_back({u, v, w});
        }
    }

    ll cmp = 0;
    for (ll i = 0; i < dsu.n; i++) if (dsu.par[i] == i) cmp++;
    if (cmp != 1) return {false, W{}};
    return {true, cst};
}

template<typename W>
pair<bool, W> prim_mst(ll n, vector<vector<pair<ll, W>>>& adj, ll st = 0) {
    W MAXX = numeric_limits<W>::max();
    vector<bool> vis(n, false);
    vector<W> maxm(n, MAXX);

    priority_queue<pair<W,ll>, vector<pair<W,ll>>, greater<>> pq;

    maxm[st] = 0;
    pq.push({0, st});
    W cst = 0;
    ll cnt = 0;

    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (vis[u]) continue;

        vis[u] = true;
        cst += w;
        cnt++;

        for (auto [v, wt] : adj[u]) {
            if (!vis[v] && wt < maxm[v]) {
                maxm[v] = wt;
                pq.push({wt, v});
            }
        }
    }

    if (cnt != n) return {false, W{}};
    return {true, cst};
}
