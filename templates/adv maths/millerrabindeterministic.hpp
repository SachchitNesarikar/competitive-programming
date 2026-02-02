bool miller_rabin(ll n) {
    if (n < 2) return false;

    for (ll p : {2,3,5,7,11,13,17,19,23,29,31,37}) if (n % p == 0) return n == p;

    ll d = n - 1, s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    vector<ll> b = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};

    for (ll a : b) {
        if (a % n == 0) continue;

        ll x = power(a, d, n);
        if (x == 1 || x == n - 1) continue;
        
        bool c = true;
        for (int r = 1; r < s; r++) {
            x = mod_mul(x, x, n);
            if (x == n - 1) {
                c = false;
                break;
            }
        }

        if (c) return false;
    }

    return true;
}
