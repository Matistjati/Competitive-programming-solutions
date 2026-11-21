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

int hopcroftKarp(vector<vi>& g, vi& r) {
	int n = sz(g), res = 0;
	vi l(n, -1), q(n), d(n);
	auto dfs = [&](auto f, int u) -> bool {
		int t = exchange(d[u], 0) + 1;
		for (int v : g[u])
			if (r[v] == -1 || (d[r[v]] == t && f(f, r[v])))
				return l[u] = v, r[v] = u, 1;
		return 0;
	};
	for (int t = 0, f = 0;; t = f = 0, d.assign(n, 0)) {
		rep(i,n) if (l[i] == -1) q[t++] = i, d[i] = 1;
		rep(i,t) for (int v : g[q[i]]) {
			if (r[v] == -1) f = 1;
			else if (!d[r[v]]) d[r[v]] = d[q[i]] + 1, q[t++] = r[v];
		}
		if (!f) return res;
		rep(i,n) if (l[i] == -1) res += dfs(dfs, i);
	}
}

void solve() {
    int c,d,v;
	cin >> c >> d >> v;
	vector<pair<string,string>> ppl(v);
	vi remap1(v), remap2(v);
	int pp1 = 0, pp2 = 0;
	rep(i,v) {
		cin >> ppl[i].first >> ppl[i].second;
		if (ppl[i].first[0] == 'D') remap1[i] = pp1++;
		if (ppl[i].first[0] == 'C') remap2[i] = pp2++;
	}

	vvi adj(pp1);
	rep(i,v) if (ppl[i].first[0] == 'D') rep(j,v) if (ppl[j].first[0] == 'C') {
		if (ppl[i].first == ppl[j].second || ppl[i].second == ppl[j].first) {
			adj[remap1[i]].push_back(remap2[j]);
		}
	}
	vi r(v, -1);
	cout << v - hopcroftKarp(adj, r) << '\n';
}

int main() {
	cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;
    while (t--) {solve();}
}
