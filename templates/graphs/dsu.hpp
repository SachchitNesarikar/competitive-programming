#pragma once
#include <bits/stdc++.h>
using namespace std;

/*
- supports any node type T (int, ll, etc.)
- internally compressed
- supports:
  cycle checking
  component size
  bipartite checking
  xor / parity constraints
*/

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }

    template <class T, class U>
    size_t operator()(const pair<T, U>& p) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        uint64_t h1 = splitmix64((uint64_t)p.first + FIXED_RANDOM);
        uint64_t h2 = splitmix64((uint64_t)p.second + FIXED_RANDOM);
        return h1 ^ (h2 >> 1);
    }
};

template <class K, class V>
using umap = unordered_map<K, V, custom_hash>;

template<typename T>
struct DSU {
    int n;
    umap<T,int> id;
    vector<T> rid;

    vector<int> par, rnk, sz;
    vector<bool> bipartite;
    vector<pair<int,int>> parity;

    DSU() : n(0) {}

    // add node if not present
    int get_id(const T& x) {
        if (!id.count(x)) {
            int idx = n++;
            id[x] = idx;
            rid.push_back(x);

            par.push_back(idx);
            rnk.push_back(0);
            sz.push_back(1);
            bipartite.push_back(true);
            parity.push_back({idx, 0});
        }
        return id[x];
    }

    int find_set(int v) {
        if (v == par[v]) return v;
        return par[v] = find_set(par[v]);
    }

    pair<int,int> find_parity(int v) {
        if (v == parity[v].first) return parity[v];
        auto p = find_parity(parity[v].first);
        parity[v] = {p.first, p.second ^ parity[v].second};
        return parity[v];
    }

    // union by rank (cycle checking)
    void union_rank(const T& a, const T& b) {
        int x = get_id(a);
        int y = get_id(b);
        x = find_set(x);
        y = find_set(y);
        if (x == y) return;
        if (rnk[x] < rnk[y]) swap(x, y);
        par[y] = x;
        if (rnk[x] == rnk[y]) rnk[x]++;
    }

    // union by size
    void union_size(const T& a, const T& b) {
        int x = get_id(a);
        int y = get_id(b);
        x = find_set(x);
        y = find_set(y);
        if (x == y) return;
        if (sz[x] < sz[y]) swap(x, y);
        par[y] = x;
        sz[x] += sz[y];
    }

    // add constraint: color[a] XOR color[b] = 1
    void add_edge(const T& a, const T& b) {
        int x = get_id(a);
        int y = get_id(b);

        auto [px, vx] = find_parity(x);
        auto [py, vy] = find_parity(y);

        if (px == py) {
            bipartite[px] &= (vx != vy);
        } else {
            if (rnk[px] < rnk[py]) {
                swap(px, py);
                swap(vx, vy);
            }
            par[py] = px;
            parity[py] = {px, vx ^ vy ^ 1};
            bipartite[px] &= bipartite[py];
            if (rnk[px] == rnk[py]) rnk[px]++;
        }
    }

    bool is_bipartite(const T& x) {
        int v = get_id(x);
        return bipartite[find_parity(v).first];
    }

    int component_size(const T& x) {
        int v = get_id(x);
        return sz[find_set(v)];
    }

    // check if two nodes are in same component
    bool same(const T& a, const T& b) {
        return find_set(get_id(a)) == find_set(get_id(b));
    }

    // xor value between a and b (only valid if same component)
    int xor_between(const T& a, const T& b) {
        int x = get_id(a);
        int y = get_id(b);
        auto [px, vx] = find_parity(x);
        auto [py, vy] = find_parity(y);
        if (px != py) return -1; // undefined
        return vx ^ vy;
    }
};

// cycle checking type dsu : use union_rank(u,v), if same(u,v) then cycle
// component size type dsu : use union_size(u,v) and component_size(v)
// bipartite checking type dsu : use add_edge(u,v), check is_bipartite(v)
// xor / parity constraint type dsu : use add_edge(u,v), xor(u,v) = xor_between(u,v)
// mixed constraints type dsu : parity + bipartite handled together via add_edge

//learnings :
// do NOT mix union_rank / union_size with add_edge
// for parity or bipartite problems, ONLY use add_edge
