# Weighted Graph

```cpp
vvp g(n);
    rep(i,m){
     	ll u,v,c;
     	cin >> u >> v >> c;
     	--u; --v;
     	g[u].push_back({c,v});
     	g[v].push_back({c,u});
    }
```
