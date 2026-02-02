ll maxx = LLONG_MAX;

struct SP {
    ll n;
    vector<vector<pair<ll,ll>>> adj;

    SP(ll n) : n(n) {
        adj.assign(n, {});
    }

    void add_edge(ll u, ll v, ll w = 1, bool dir = true) {
        adj[u].push_back({v, w});
        if (!dir) adj[v].push_back({u, w});
    }

    vector<ll> bfs(ll src) {
        vector<ll> dist(n, -1);
        queue<ll> q;
        dist[src] = 0;
        q.push(src);

        while (!q.empty()) {
            ll u = q.front(); q.pop();
            for (auto [v, w] : adj[u]) {
                (void)w; // ignore weight
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        return dist;
    }

    vector<ll> bfs01(ll src) {
        deque<ll> dq;
        vector<ll> dist(n, LLONG_MAX);
        dist[src] = 0;
        dq.push_front(src);

        while (!dq.empty()) {
            ll u = dq.front(); dq.pop_front();
            for (auto [v, w] : adj[u]) {
                if (w != 0 && w != 1) continue;
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    if (w == 0) dq.push_front(v);
                    else dq.push_back(v);
                }
            }
        }
        return dist;
    }

    vector<ll> dijkstra(ll src) {
        vector<ll> dist(n, LLONG_MAX);
        priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d != dist[u]) continue;

            for (auto [v, w] : adj[u]) {
                if (dist[v] > d + w) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    }

    pair<vector<ll>, bool> bellman_ford(ll src) {
        vector<ll> dist(n, LLONG_MAX);
        dist[src] = 0;

        for (ll i = 0; i < n - 1; i++) {
            bool rlx = false;
            for (ll u = 0; u < n; u++) {
                if (dist[u] == LLONG_MAX) continue;
                for (auto [v, w] : adj[u]) {
                    if (dist[v] > dist[u] + w) {
                        dist[v] = dist[u] + w;
                        rlx = true;
                    }
                }
            }
            if (!rlx) break;
        }

        for (ll u = 0; u < n; u++) {
            if (dist[u] == LLONG_MAX) continue;
            for (auto [v, w] : adj[u]) {
                if (dist[v] > dist[u] + w) return {dist, true}; 
            }
        }
        return {dist, false};
    }

    vector<vector<ll>> floyd_warshall() {
        vector<vector<ll>> dist(n, vector<ll>(n, LLONG_MAX));
        for (ll i = 0; i < n; i++) dist[i][i] = 0;

        for (ll u = 0; u < n; u++) {
            for (auto [v, w] : adj[u]) {
                dist[u][v] = min(dist[u][v], w);
            }
        }

        for (ll k = 0; k < n; k++) {
            for (ll i = 0; i < n; i++) {
                for (ll j = 0; j < n; j++) {
                    if (dist[i][k] < LLONG_MAX && dist[k][j] < LLONG_MAX)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }

        return dist;
    }

    bool johnson(vector<vector<ll>>& all_dist) {
        vector<vector<pair<ll,ll>>> adj2 = adj;
        adj2.push_back({});
        for (ll i = 0; i < n; i++) adj2[n].push_back({i, 0});

        vector<ll> h(n + 1, LLONG_MAX);
        h[n] = 0;

        for (ll i = 0; i < n; i++) {
            for (ll u = 0; u <= n; u++) {
                if (h[u] == LLONG_MAX) continue;
                for (auto [v, w] : adj2[u]) {
                    if (h[v] > h[u] + w)
                        h[v] = h[u] + w;
                }
            }
        }

        for (ll u = 0; u <= n; u++) {
            if (h[u] == LLONG_MAX) continue;
            for (auto [v, w] : adj2[u]) {
                if (h[v] > h[u] + w) return false;
            }
        }

        vector<vector<pair<ll,ll>>> nadj(n);
        for (ll u = 0; u < n; u++) {
            for (auto [v, w] : adj[u]) {
                nadj[u].push_back({v, w + h[u] - h[v]});
            }
        }

        all_dist.assign(n, vector<ll>(n, LLONG_MAX));
        for (ll i = 0; i < n; i++) {
            priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<>> pq;
            vector<ll> dist(n, LLONG_MAX);
            dist[i] = 0;
            pq.push({0, i});

            while (!pq.empty()) {
                auto [d, u] = pq.top(); pq.pop();
                if (d != dist[u]) continue;
                for (auto [v, w] : nadj[u]) {
                    if (dist[v] > d + w) {
                        dist[v] = d + w;
                        pq.push({dist[v], v});
                    }
                }
            }

            for (ll j = 0; j < n; j++) if (dist[j] < LLONG_MAX) all_dist[i][j] = dist[j] - h[i] + h[j];
        }
        return true;
    }
};

vector<vector<ll>> mod_djikstra(ll n, ll src, vector<vector<pair<ll,ll>>>& adj) {
    vector<vector<ll>> dist(n, vector<ll>(2, maxx));

    priority_queue<tuple<ll,ll,ll>, vector<tuple<ll,ll,ll>>, greater<>> pq;

    dist[src][0] = 0;
    pq.push({0, src, 0});

    while (!pq.empty()) {
        auto [d, u, used] = pq.top();
        pq.pop();

        if (d != dist[u][used]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[v][used] > d + w) {
                dist[v][used] = d + w;
                pq.push({dist[v][used], v, used});
            }

            if (used == 0) {
                ll nd = d + w / 2;
                if (dist[v][1] > nd) {
                    dist[v][1] = nd;
                    pq.push({nd, v, 1});
                }
            }
        }
    }
    return dist;
}

vector<ll> dial(ll n, ll src, ll C, vector<vector<pair<ll,ll>>>& adj) {
    vector<ll> dist(n, maxx);

    vector<vector<ll>> b(C * n + 1);
    dist[src] = 0;
    b[0].push_back(src);

    ll idx = 0;
    while (idx < (ll)b.size()) {
        if (b[idx].empty()) {
            idx++;
            continue;
        }

        ll u = b[idx].back();
        b[idx].pop_back();

        if (idx != dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                b[dist[v]].push_back(v);
            }
        }
    }

    return dist;
}


/*
Unweighted graph → BFS
Weights ∈ {0,1} → 0-1 BFS
Small integer weights → Dial
Non-negative weights → Dijkstra
Negative weights, no negative cycle → Bellman–Ford
Negative cycle detection → Bellman–Ford
All-pairs, dense graph → Floyd–Warshall
All-pairs, sparse + negatives → Johnson
State-based problems → Layered Dijkstra
Grid problems → BFS / 0-1 BFS / Dijkstra
k shortest paths → Dijkstra variants (later)
*/