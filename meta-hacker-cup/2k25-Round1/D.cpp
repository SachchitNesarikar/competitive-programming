#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

string solve() {
    ll n, b = 0;
    string s;
    cin >> n >> s;
    bool a = false;

    for (ll i = n - 1; i >= 0; i--) {
        if (s[i] == 'A') b++;
        else b--;
        if (b > 0) {
            a = true;
            break;
        }
    }

    return a ? "Alice" : "Bob";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t = 1;
    cin >> t;
    for (ll i = 1; i <= t; i++) cout << "Case #" << i << ": " << solve() << "\n";
}

