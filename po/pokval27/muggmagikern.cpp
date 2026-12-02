#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
using p2 = pair<ll, ll>;
const ll inf = 1e18;

#define rep(i,n) for (ll i = 0; i < (n); i++)
#define repp(i,a,n) for (ll i = (a); i < (n); i++)
#define repe(i, arr) for (auto& i : arr)
#define all(x) begin(x),end(x)
#define sz(x) ((ll)(x).size())


int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n,l,s,t;
    cin >> n >> l >> s >> t;
    s--; t--;
    vi dp(n, inf);
    dp[s] = 0;

    rep(i,l) {
        int a,b;
        cin >> a >> b;
        a--; b--;
        ll da = dp[a];
        ll db = dp[b];
        dp[b] = min(db+1,da);
        dp[a] = min(da+1,db);
    }

    cout << dp[t] << '\n';

    return 0;
}
