//#pragma GCC optimize("O3,unroll-loops")

#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace chrono;
using namespace __gnu_pbds;

#define ll long long
#define ld long double
#define iBIG __int128

#define MOD 1000000007
#define MOD1 998244353
#define INF 1e18
const int mod = MOD;

#define f0r(n) for (int i = 0; i < n; i++)
#define fir(i, n, k) for (int x = i; x < n; x += k)
#define fxr(a,x) for (auto& x : a) 

#define eb emplace_back
#define ff first
#define ss second
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end() 

std::ostream& operator<<(std::ostream& dest, iBIG value) {
    std::ostream::sentry s(dest);
    if (s) {
        __uint128_t tmp = value < 0 ? -value : value;
        char buffer[128];
        char* d = std::end(buffer);
        do {
            --d;
            *d = "0123456789"[tmp % 10];
            tmp /= 10;
        } while (tmp != 0);
        if (value < 0) {
            --d;
            *d = '-';
        }
        int len = std::end(buffer) - d;
        if (dest.rdbuf()->sputn(d, len) != len) {
            dest.setstate(std::ios_base::badbit);
        }
    }
    return dest;
}

iBIG read() {
    iBIG x = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + ch - '0';
        ch = getchar();
    }
    return x * f;
}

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
};

template<typename K, typename V>
using umap = unordered_map<K, V, custom_hash>;

template<typename K>
using uset = unordered_set<K, custom_hash>;

#define PI 3.141592653589793238462

//<-------------------------------------------------------------- Math ---------------------------------------------------------->//
//<-------------------------------------------------------------- Basics ----------------------------------------------------------------->//
bool pow2(ll n) {
    return n > 0 && (n & (n - 1)) == 0;
}

ll root(ll x, ll n) {
    return pow(x, 1.0 / n);
}
 
bool sqrt(ll i) {
    if (i < 0) return false;
    ll r = sqrtl(i);
    return r * r == i;
}

ll gcd(ll a, ll b) {
    return b ? gcd(b, a % b) : a;
}

tuple<ll, ll, ll> gcd_extended(ll a, ll b) {
    if (b == 0) return {a, 1, 0};

    auto [g, x1, y1] = gcd_extended(b, a % b);
    ll x = y1;
    ll y = x1 - (a / b) * y1;

    return {g, x, y};
}
// ax + by = g
 
ll lcm(ll a, ll b) {
    return (a / gcd(a, b)) * b;
}

vector<ll> div(ll n) {
    if (n == 1) return {1};
    
    vector<ll> res = {1};
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) res.push_back(i);
        if (i != n / i) res.push_back(n / i); 
    }
    
    return res;
}
// non triv - returns the largest divisor of n other than n itself

vector<ll> factorisation(ll n) {
    vector<ll> fctrs;
    for (ll i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            fctrs.push_back(i);
            n /= i;
        }
    }

    if (n > 1) fctrs.push_back(n);
    return fctrs;
}

pair<ll, ll> fib (ll n, ll m) {
    if (n == 0) return {0 , 1};
    auto [a , b] = fib ( n >> 1 , m );

    iBIG c = (iBIG) a * ((2 * b - a + m) % m) % m;
    iBIG d = ((iBIG) a * a + (iBIG) b * b) % m;
    return (n & 1) ? make_pair ((ll) d, (ll) ((c + d) % m)) : make_pair ((ll) c , (ll) d);
}

//<-------------------------------------------------------------- Primes ----------------------------------------------------------------->//

bool check_prime(ll n) {
    if (n <= 1) return false;
    for (ll i = 2; i * i <= n; i++) if (n % i == 0) return false;
    return true;
}

vector<bool> sieve(ll n) {
    vector<bool> prime(n + 1, true);
    prime[0] = prime[1] = false;

    for (ll i = 2; i * i <= n; i++) {
        if (prime[i]) {
            for (ll j = i * i; j <= n; j += i) {
                prime[j] = false;
            }
        }
    }
    return prime;
}
 
//<-------------------------------------------------------------- Modular Arithmetic ---------------------------------------------------------->//

ll power(ll a, ll b, ll m = mod) {
    ll res = 1;
    while (b) {
        if (b & 1) res = (res * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return res;
}
 
ll mod_inv(ll a, ll m = mod) {
    return power(a, m - 2, m);
}
 
ll mod_add(ll a, ll b, ll m = mod) {
    return ((a % m + b % m) % m + m) % m;
}
 
ll mod_sub(ll a, ll b, ll m = mod) {
    return ((a % m - b % m) % m + m) % m;
}
 
ll mod_mul(ll a, ll b, ll m = mod) {
    return (iBIG)a * b % m;
}
 
ll mod_div(ll a, ll b, ll m = mod) {
    return mod_mul(a, mod_inv(b, m), m);
}

ll lcm_mod(ll a, ll b, ll mod) {
    return mod_mul(a, mod_div(b, gcd(a, b), mod), mod);
}

ll mod_inv_euclidean(ll a, ll m) {
    if (gcd(a, m) != 1) return -1;

    ll m0 = m, x0 = 0, x1 = 1;
    while (a > 1) {
        ll q = a / m;
        ll t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    return (x1 + m0) % m0;
}
// ax + by = gcd(a, b)

ll crt (ll a , ll m1 , ll b , ll m2) {
    ll g = gcd(m1 , m2);
    ll m = m2 / g;

    ll t = ((b - a) / g) % m;
    if (t < 0) t += m;

    ll x = (iBIG) t * mod_inv_euclidean(m1 / g % m , m) % m;
    ll n = a + (iBIG) m1 * x;
    ll l = m1 / g * m2;
    return ( n % l + l ) % l;
}

ll phi(ll x) {
    ll res = x;
    for (ll i = 2; i * i <= x; i++) {
        if (x % i == 0) {
            while (x % i == 0) x /= i;
            res -= res / i;
        }
    }
    if (x > 1) res -= res / x;
    return res;
}

//<-------------------------------------------------------------- PnC ---------------------------------------------------------------------->//

ll nCk(ll n, ll k) {
    if (k > n) return 0;
    ll res = 1;
    for (ll i = 0; i < k; i++) {
        res = mod_mul(res, (n - i));
        res = mod_mul(res, mod_inv(i + 1));
    }
    return res;
}

//<-------------------------------------------------------------- Matrices ---------------------------------------------------------------->//

struct Matrix {
    int rows, cols;
    vector<vector<ll>> data;

    Matrix(int r, int c) : rows(r), cols(c), data(r, vector<ll>(c, 0)) {}

    Matrix operator*(const Matrix &other) const {
        if (cols != other.rows) {
            throw invalid_argument("Matrix dimensions do not allow multiplication.");
        }

        Matrix result(rows, other.cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < other.cols; j++) {
                for (int k = 0; k < cols; k++) {
                    result.data[i][j] = (result.data[i][j] + data[i][k] * other.data[k][j]) % mod;
                }
            }
        }
        return result;
    }

    void makeIdentity() {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = (i == j ? 1 : 0);
    }

    void print() const {
        for (const auto &row : data) {
            for (ll val : row) {
                cout << val << " ";
            }
            cout << "\n";
        }
    }

    Matrix operator+(const Matrix &other) const {
        assert(rows == other.rows && cols == other.cols);
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    Matrix operator-(const Matrix &other) const {
        assert(rows == other.rows && cols == other.cols);
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.data[i][j] = data[i][j] - other.data[i][j];
        return result;
    }

    Matrix transpose() const {
        Matrix result(cols, rows);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.data[j][i] = data[i][j];
        return result;
    }

    ll determinant() const {
        assert(rows == cols);
        if (rows == 2) {
            return data[0][0] * data[1][1] - data[0][1] * data[1][0];
        }
        throw runtime_error("Determinant not implemented for size > 2");
    }
};

Matrix expo(Matrix base, ll exp) {
    if (base.rows != base.cols) {
        throw invalid_argument("Exponentiation only applies to square matrices.");
    }

    Matrix result(base.rows, base.cols);
    result.makeIdentity();

    while (exp > 0) {
        if (exp % 2 == 1) result = result * base;
        base = base * base;
        exp /= 2;
    }

    return result;
}

Matrix translate(Matrix mat, const vector<ll> &shift) {
    if (shift.size() != mat.cols - 1) {
        throw invalid_argument("Shift vector should match the number of spatial dimensions.");
    }
    for (int i = 0; i < mat.rows; i++) {
        for (int j = 0; j < shift.size(); j++) {
            mat.data[i][j] += shift[j];
        }
    }
    return mat;
}

Matrix scale(Matrix mat, const vector<ll> &factors) {
    if (factors.size() != mat.cols - 1) {
        throw invalid_argument("Scaling vector should match spatial dimensions.");
    }
    for (int i = 0; i < mat.rows; i++) {
        for (int j = 0; j < factors.size(); j++) {
            mat.data[i][j] *= factors[j];
        }
    }
    return mat;
}

Matrix rotate(Matrix mat, int axis1, int axis2, ll angle) {
    if (axis1 >= mat.cols - 1 || axis2 >= mat.cols - 1) {
        throw invalid_argument("Invalid rotation axes.");
    }

    ll rad = angle * PI / 180.0; // Convert degrees to radians

    Matrix R(mat.cols, mat.cols);
    R.makeIdentity();
    R.data[axis1][axis1] = cos(rad);
    R.data[axis1][axis2] = -sin(rad);
    R.data[axis2][axis1] = sin(rad);
    R.data[axis2][axis2] = cos(rad);

    return mat * R;
}

void solve() {
    ll n, a, b;
    cin >> n >> a >> b;

    vector<ll> pr = factorisation(b);
    umap<ll, ll> pf;
    for (ll p : pr) pf[p]++;

    vector<pair<ll, ll>> arr(pf.begin(), pf.end());
    vector<ll> div = {1};

    for (auto [p, e] : arr) {
        vector<ll> ndiv;
        ll m = 1;

        for (ll i = 0; i <= e; i++) {
            for (auto d : div) ndiv.push_back(d * m);
            m *= p;
        }

        div.swap(ndiv);
    }

    auto C = [&](ll k) -> ll {
        if (k == 0) return 1;

        ll p = 1, q = 1;
        for (ll i = 0; i < k; i++) p = mod_mul(p, (n + i) % mod), q = mod_mul(q, (i + 1) % mod);
        return mod_mul(p, mod_inv(q));
    };

    auto f = [&](ll x) -> ll {
        vector<ll> fctrs = factorisation(x);
        umap<ll, ll> exp;
        for (auto p : fctrs) exp[p]++;

        ll res = 1;
        for (auto [p, e] : exp) res = mod_mul(res, C(e));
        return res;
    };

    ll res = 0;
    for (ll x : div) {
        if (x > a) continue;
        ll y = b / x, w1 = f(x), w2 = f(y);
        res = mod_add(res, mod_mul(w1, w2));
    }

    static ll cs = 1;
    cout << "Case #" << cs++ << ": " << res % mod << "\n";
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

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