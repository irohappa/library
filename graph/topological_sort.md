# Topological Sort

```cpp
queue<ll> q;
    rep(i,n) if(deg[i] == 1) q.push(i);
    while(!q.empty()){
        ll v = q.front();
        q.pop();
        for(auto u:g[v]){
            --deg[u];
            if(deg[u]==1)q.push(u);
        }
    }
```
