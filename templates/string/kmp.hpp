vector<ll> f(string& s) {
    ll n = s.size();
    vector<ll> pi(n);
    for (ll i = 1; i < n; i++) {
        ll j = pi[i-1];
        while (j > 0 && s[i] != s[j]) j = pi[j-1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

vector<ll> kmp_match(string& t, string& p) {
    string s = p + "#" + t;
    vector<ll> pi = f(s);
    vector<ll> res;
    for (ll i = p.size() + 1; i < s.size(); i++) if (pi[i] == (ll)p.size()) res.push_back(i - 2*p.size());
    return res;
}
