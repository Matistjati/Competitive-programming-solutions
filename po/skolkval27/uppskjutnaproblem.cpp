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

int dp[1<<8],newdp[1<<8];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s;
    cin >> s;
    repe(c,s) c-='0';

    rep(i,sz(s)) {
        fill(all(newdp), 1e9);
        rep(mask,1<<8) {
            auto cost = [&](int par) {
                int ret = 0;
                repp(j,max(0LL, i-8), i) {
                    if (j+s[j]>i && i+s[i]>j+s[j]) {
                        ret += par == (mask >> (i-j-1))%2;
                    }
                }
                return ret;
            };
            newdp[(mask<<1)&~(1LL<<8) | 1] = min(newdp[(mask<<1)&~(1LL<<8) | 1], dp[mask]+cost(1));
            newdp[(mask<<1)&~(1LL<<8) | 0] = min(newdp[(mask<<1)&~(1LL<<8) | 0], dp[mask]+cost(0));
        }
        swap(dp,newdp);
    }

    cout << *min_element(all(dp)) << '\n';

    return 0;
}
