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
    
    int n;
    cin >> n;
    
    vector<char> isprime(n+1, 1);
    repp(i,2,n+1) {
        if (!isprime[i]) continue;
        if (i*i>n) break;
        for (int j = i+i; j <= n; j+=i) {
            isprime[j] = 0;
        }
    }

    vector<int> arrows(n);
    rep(i,n) cin >> arrows[i];

    repp(d,2,n+1) {
        if (!isprime[d] || n%d!=0) continue;
        int k = n/d;
        vector<int> pat(k);
        rep(i,k) pat[i]=(arrows[i+1]-arrows[i]+8) % 8;
        int s = arrows[0];
        bool good = true;

        repp(i,1,n) {
            s += pat[(i-1)%k];
            s %= 8;
            if (s!=arrows[i]) {
                good=false;
                break;
            }
        }

        if (good) {
            cout << (s + pat[(n-1)%k]) % 8 << '\n';
            return 0;
        }
    }
    assert(0);

    return 0;
}
