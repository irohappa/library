# Graph

```cpp
vvi g(n);
    rep(i,m){
     	int u,v;
     	cin >> u >> v;
     	--u; --v;
     	g[u].push_back(v);
     	g[v].push_back(u);
    }
```
