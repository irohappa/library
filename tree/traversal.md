# Traversal

```cpp
vp dist(n);
    rep(i,n) dist[i].second = i;
    function<void(ll,ll)> dfs = [&](ll v,ll pre){
        for(auto u:g[v]){
            if(u == pre) continue;
            dist[u].first = dist[v].first + 1;
            dfs(u,v);
        }
        return;
    };
    dfs(0,-1);
    sort(rall(dist));
    for(auto x:dist){
        ll v = x.second;
    }
```
