//#pragma GCC optimize("O3,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace chrono;
using namespace __gnu_pbds;

#define ll long long
#define ull unsigned long long
#define ld long double
#define iBIG __int128
#define uBIG __uint128_t

#define MAXX1 (ll)4e18
#define MAXX2 (int)2e9
#define EPS 1e-9
#define PI 3.141592653589793238462
#define E 2.71828182845904523536

#define MOD 1000000007
#define MOD1 998244353
#define MOD2 1000000009
#define MOD3 1000003
#define MOD4 1000000000039LL
const ll mod = MOD1;

template <typename T>
using ordset = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

template <typename T>
using ordmset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((int)(x).size())
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

#define DEBUG 1
#if DEBUG
#define del cout << '\n'
#define debug(...) _debug(#__VA_ARGS__, __VA_ARGS__)
template <class X, class Y>
ostream& operator<<(ostream& os, pair<X, Y> const& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}
template <class Ch, class Tr, class Container>
basic_ostream<Ch, Tr>& operator<<(basic_ostream<Ch, Tr>& os, Container const& x) {
    int i = 0, n = (int) distance(x.begin(), x.end());
    os << "{ ";
    for (const auto& y : x) os << y << (++i < n ? ", " : "");
    return os << " }";
}
template <typename... Args>
void _debug(const char* names, Args&&... args) {
    string_view s(names);
    cout << "{ ";
    size_t i = 0, cnt = 0, n = sizeof...(args);
    auto next = [&]() {
        while (i < s.size() && (s[i] == ' ' || s[i] == ',')) ++i;
        size_t st = i;
        while (i < s.size() && s[i] != ',') ++i;
        return s.substr(st, i - st);
    };
    ((cout << next() << ": " << args << (++cnt < n ? ", " : "")), ...);
    cout << " }" << '\n';
}
#else
#define del
#define debug(...)
#endif

#ifdef __SIZEOF_INT128__
#include <string>
ostream& operator<<(ostream& os, __int128 x) {
    if (x == 0) return os << "0";
    string s;
    bool neg = x < 0;
    if (neg) x = -x;
    while (x > 0) {
        s += char('0' + (x % 10));
        x /= 10;
    }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return os << s;
}
#endif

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

template <class K>
using uset = unordered_set<K, custom_hash>;


void solve() {
    
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        auto start1 = high_resolution_clock::now();

        solve();

        auto stop1 = high_resolution_clock::now();

        auto time = duration_cast<microseconds>(stop1 - start1);
        
        //cerr << "Time: " << time . count() / 1000 << "\n";
    }
}

/* most used + short version template!

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

void solve() {
  
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();
}

try usin ll to avoid overflows! */