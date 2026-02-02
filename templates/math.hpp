#pragma once
#include <bits/stdc++.h>
using namespace std;

/* ============================================================= Math =========================================================== */
/* ============================================================= Basics ========================================================= */

// power of 2 check
template<typename T>
bool pow2(T n) {
    return n > 0 && (n & (n - 1)) == 0;
}

// nth root (approx, integer truncation)
template<typename T>
T root(T x, T n) {
    return pow((long double)x, 1.0L / (long double)n);
}

// perfect square check
template<typename T>
bool sqrt(T i) {
    if (i < 0) return false;
    T y = std::sqrt((long double)i);
    return y *y == i || (y + 1) * (y + 1) == i;
}

// gcd
template<typename T>
T gcd(T a, T b) {
    return b ? gcd(b, a % b) : a;
}

// extended gcd
template<typename T>
tuple<T, T, T> gcd_extended(T a, T b) {
    if (b == 0) return {a, 1, 0};

    auto [g, x1, y1] = gcd_extended(b, a % b);
    T x = y1;
    T y = x1 - (a / b) * y1;

    return {g, x, y};
}
// ax + by = g

// l
template<typename T>
T l(T a, T b) {
    return (a / gcd(a, b)) * b;
}

// divisors (non triv - returns the largest divisor of n other than n itself)
template<typename T>
vector<T> div(T n) {
    if (n == 1) return {1};

    vector<T> res = {1};
    for (T i = 2; i * i <= n; i++) {
        if (n % i == 0) res.push_back(i);
        if (i != n / i) res.push_back(n / i);
    }
    return res;
}

// prime factorisation
template<typename T>
vector<T> factorisation(T n) {
    vector<T> fact;
    for (T i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            fact.push_back(i);
            n /= i;
        }
    }
    if (n > 1) fact.push_back(n);
    return fact;
}

// fibonacci (fast doubling, modular)
template<typename T>
pair<T, T> fib(T n, T m) {
    if (n == 0) return {0, 1};
    auto [a, b] = fib(n >> 1, m);

    iBIG c = ( (iBIG)a * ((2 * b - a + m) % m) ) % m;
    iBIG d = ( (iBIG)a * a + (iBIG)b * b ) % m;

    if (n & 1) return {(T)d, (T)((c + d) % m)};
    return {(T)c, (T)d};
}

/* ============================================================= Primes ========================================================= */

template<typename T>
bool check_prime(T n) {
    if (n <= 1) return false;
    for (T i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

template<typename T>
vector<bool> sieve(T n) {
    vector<bool> prime(n + 1, true);
    if (n >= 0) prime[0] = false;
    if (n >= 1) prime[1] = false;

    for (T i = 2; i * i <= n; i++) {
        if (prime[i]) {
            for (T j = i * i; j <= n; j += i)
                prime[j] = false;
        }
    }
    return prime;
}

/* ============================================================= Modular Arithmetic ============================================= */

template<typename T>
T power(T a, T b, T m) {
    T res = 1;
    while (b) {
        if (b & 1) res = (res * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return res;
}

template<typename T>
T mod_inv(T a, T m) {
    return power(a, m - 2, m);
}

template<typename T>
T mod_add(T a, T b, T m) {
    return ((a % m + b % m) % m + m) % m;
}

template<typename T>
T mod_sub(T a, T b, T m) {
    return ((a % m - b % m) % m + m) % m;
}

template<typename T>
T mod_mul(T a, T b, T m) {
    return ( (iBIG)(a % m) * (b % m) ) % m;
}

template<typename T>
T mod_div(T a, T b, T m) {
    return mod_mul(a, mod_inv(b, m), m);
}

template<typename T>
T lcm_mod(T a, T b, T m) {
    return mod_mul(a, mod_div(b, gcd(a, b), m), m);
}

// euclidean inverse
template<typename T>
T mod_inv_euclidean(T a, T m) {
    if (gcd(a, m) != 1) return -1;

    T m0 = m, x0 = 0, x1 = 1;
    while (a > 1) {
        T q = a / m;
        T t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    return (x1 + m0) % m0;
}
// ax + by = gcd(a, b)

template<typename T>
T mod_norm(T x, T m) {
    x %= m;
    if (x < 0) x += m;
    return x;
}

// chinese remainder theorem (2 equations)
template<typename T>
pair<T, T> crt_merge(T a1, T m1, T a2, T m2) {
    T x, y;
    T g = gcd_extended(m1, m2).get<0>();

    if ((a2 - a1) % g != 0) return {0, -1}; 
    T l = m1 / g * m2;

    T m3 = m2 / g;
    T t = mod_norm((a2 - a1) / g, m3);
    T inv = mod_inv_euclidean((m1 / g) % m3, m3);

    T k = mod_norm((iBIG)t * inv, m3);
    T res = mod_norm(a1 + (iBIG)m1 * k, l);

    return {res, l};
}

template<typename T>
pair<T, T> crt_general(vector<T>& a, vector<T>& m) {
    T c1 = a[0];
    T c2 = m[0];

    for (int i = 1; i < (int)a.size(); i++) {
        auto [na, nm] = crt_merge(c1, c2, a[i], m[i]);
        if (nm == -1) return {0, -1};
        c1 = na;
        c2 = nm;
    }
    return {c1, c2};
}

// euler totient
template<typename T>
T phi(T x) {
    T res = x;
    for (T i = 2; i * i <= x; i++) {
        if (x % i == 0) {
            while (x % i == 0) x /= i;
            res -= res / i;
        }
    }
    if (x > 1) res -= res / x;
    return res;
}

/* ============================================================= PnC ============================================================ */

template<typename T>
T nCk(T n, T k, T mod) {
    if (k > n) return 0;
    T res = 1;
    for (T i = 0; i < k; i++) {
        res = mod_mul(res, (n - i), mod);
        res = mod_mul(res, mod_inv(i + 1, mod), mod);
    }
    return res;
}

/* ============================================================= Matrices ======================================================= */

template<typename T>
struct Matrix {
    int rows, cols;
    vector<vector<T>> data;

    Matrix(int y, int c) : rows(y), cols(c), data(y, vector<T>(c, 0)) {}

    Matrix operator*(const Matrix &other) const {
        Matrix result(rows, other.cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < other.cols; j++)
                for (int k = 0; k < cols; k++)
                    result.data[i][j] += data[i][k] * other.data[k][j];
        return result;
    }

    void makeIdentity() {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = (i == j);
    }

    Matrix operator+(const Matrix &o) const {
        Matrix r(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                r.data[i][j] = data[i][j] + o.data[i][j];
        return r;
    }

    Matrix operator-(const Matrix &o) const {
        Matrix r(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                r.data[i][j] = data[i][j] - o.data[i][j];
        return r;
    }

    Matrix transpose() const {
        Matrix r(cols, rows);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                r.data[j][i] = data[i][j];
        return r;
    }
};

template<typename T>
Matrix<T> expo(Matrix<T> base, long long exp) {
    Matrix<T> result(base.rows, base.cols);
    result.makeIdentity();

    while (exp > 0) {
        if (exp & 1) result = result * base;
        base = base * base;
        exp >>= 1;
    }
    return result;
}
