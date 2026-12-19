# Segment Tree On Tree

- [Edge Values](edge_values.md)
- [LCA](lca.md)

```cpp
vi in(n),out(n),dist(n),memo(n*2);
    ll t = 0;
    auto Eular_tour = [&](auto Eular_tour,ll v,ll pre)->void{
        in[v] = t++;
        for(auto u:g[v]){
            if(pre == u) continue;
            dist[u] = dist[v] + 1;
            Eular_tour(Eular_tour,u,v);
        }
        out[v] = t++;
        return;
    };
    Eular_tour(Eular_tour,0,-1);
    rep(i,n) memo[in[i]] = dist[i];
    rep(i,n) memo[out[i]] = dist[i]-1;
    segment_tree<ll> segd(memo,inf);
```
