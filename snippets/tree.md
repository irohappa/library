# Tree

```cpp

void solve(){
    ll n;
	cin >> n;
	vvi g(n);
    rep(i,n-1){
     	ll u,v;
     	cin >> u >> v;
     	--u; --v;
     	g[u].push_back(v);
     	g[v].push_back(u);
    }
	
}
```
