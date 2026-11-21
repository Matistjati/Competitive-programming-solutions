#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

typedef bitset<800> B;
typedef vector<B> vb;
vi maxClique(vb g) {
	int n = sz(g); vi deg(n), id(n), q, best; vb e(n); B P;
	rep(i,0,n) deg[i] = g[i].count(), P[i] = 1;
	for (int i = n; i--;) {
		int v = -1;
		rep(u,0,n) if (P[u] && (v < 0 || deg[u] < deg[v])) v = u;
		id[i] = v, P[v] = 0;
		rep(u,0,n) if (g[v][u]) deg[u]--;
	}
	rep(i,0,n) rep(j,0,n) e[i][j] = g[id[i]][id[j]], P[i] = 1;
	auto rec = [&](auto& self, B P) -> void {
		vi ord, col;
		int k = 0, mn = sz(best) - sz(q);
		for (B U = P; U.any(); k++)
			for (B Q = U; Q.any();) {
				int v = Q._Find_first();
				U[v] = Q[v] = 0, Q &= ~e[v];
				if (k >= mn) ord.push_back(v), col.push_back(k + 1);
			}
		for (int i = sz(ord); i--;) {
			if (sz(q) + col[i] <= sz(best)) return;
			int v = ord[i]; q.push_back(v);
			B N = P & e[v];
			if (N.any()) self(self, N);
			else if (sz(q) > sz(best)) best = q;
			q.pop_back(), P[v] = 0;
		}
	};
	rec(rec, P);
	for (int& x : best) x = id[x];
	return best;
}


int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);

    int n,m;
    cin >> n >> m;

    vb adj(n);
    rep(i,0,m) {
        int a,b;
        cin >> a >> b;
		a--; b--;
        adj[a][b]=1;
        adj[b][a]=1;
    }
    cout << sz(maxClique(adj)) << '\n';
}
