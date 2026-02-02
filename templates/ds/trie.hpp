struct BinaryTrie {
    ll LOG = 60;
    struct Node {
        ll nxt[2];
        ll cnt;
        Node() { nxt[0] = nxt[1] = -1; cnt = 0; }
    };

    vector<Node> trie;
    BinaryTrie() {
        trie.emplace_back();
    }

    void insert(ll x) {
        ll v = 0;
        trie[v].cnt++;

        for (ll i = LOG; i >= 0; i--) {
            ll b = (x >> i) & 1;
            if (trie[v].nxt[b] == -1) {
                trie[v].nxt[b] = trie.size();
                trie.emplace_back();
            }
            v = trie[v].nxt[b];
            trie[v].cnt++;
        }
    }

    ll max_xor(ll x) {
        ll v = 0;
        ll res = 0;

        for (ll i = LOG; i >= 0; i--) {
            ll b = (x >> i) & 1;
            ll req = b ^ 1;
            if (trie[v].nxt[req] != -1 &&
                trie[trie[v].nxt[req]].cnt > 0) {
                res |= (1ll << i);
                v = trie[v].nxt[req];
            } 
            
            else v = trie[v].nxt[b];
        }
        return res;
    }
};
