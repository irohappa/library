# Union Find

済み

```cpp
struct unionfind{
	ll n;
	vi par,siz,rank;
	unionfind(ll x): n(x){
		par.assign(n,-1);
		siz.assign(n,1);
		rank.assign(n,0);
	}
	ll root(ll x){
		if(par[x] == -1) return x;
		return par[x] = root(par[x]);
	}
	bool issmae(ll x,ll y){
		return root(x) == root(y);
	}
	void unite(ll x,ll y){
		x = root(x),y = root(y);
		if(x == y) return;
		if(rank[y]>rank[x]) swap(x,y);
		if(rank[x] == rank[y]) ++rank[x];
		siz[x] += siz[y];
		par[y] = x;
	}
};
```

[https://judge.yosupo.jp/problem/unionfind](https://judge.yosupo.jp/problem/unionfind)
