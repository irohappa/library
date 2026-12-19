# Lambda

```cpp
function<void(ll,ll)> dfs = [&](ll v,ll pre){
        for(auto u:g[v]){
            if(u == pre) continue;
            //dist[u] = dist[v] + 1;
            dfs(u,v);
        }
        return;
    };
```
