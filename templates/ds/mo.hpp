struct Query { ll l, r, id; };

ll B;
bool operator<(Query& a, Query& b) {
    if (a.l / B != b.l / B) return a.l < b.l;
    return (a.l / B & 1) ? a.r > b.r : a.r < b.r;
}

void Mo(vector<ll>& arr, vector<Query>& q, vector<ll>& result) {
    ll n = arr.size();
    B = sqrt(n);

    sort(q.begin(), q.end());

    ll c1 = 0, c2 = -1;
    ll curr = 0;

    auto add = [&](ll idx) {
        
    };

    auto rem = [&](ll idx) {
       
    };

    for (auto& q : q) {
        while (c1 > q.l) add(--c1);
        while (c2 < q.r) add(++c2);
        while (c1 < q.l) rem(c1++);
        while (c2 > q.r) rem(c2--);
        result[q.id] = curr;
    }
}
