# Euler Tour

```cpp
vi in(n),out(n),dist(n);
    ll t = 0;
    auto Eular_tour = [&](auto Eular_tour,ll v = 0,ll pre = -1)->void{
        in[v] = t++;
        for(auto u:g[v]){
            if(pre == u) continue;
            dist[u] = dist[v] + 1;
            Eular_tour(Eular_tour,u,v);
        }
        out[v] = t++;
        return;
    };
```
