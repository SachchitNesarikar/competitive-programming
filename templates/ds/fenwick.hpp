template<typename T>
struct Fenwick {
    int n;
    vector<T> bit;

    Fenwick(int n) : n(n) {
        bit.assign(n+1, 0);
    }

    void add(int i, T v) {
        for (++i; i <= n; i += i & -i)
            bit[i] += v;
    }

    T sum(int i) {
        T s = 0;
        for (++i; i > 0; i -= i & -i)
            s += bit[i];
        return s;
    }

    T range_sum(int l, int r) {
        if (l > r) return 0;
        return sum(r) - (l ? sum(l-1) : 0);
    }
};
