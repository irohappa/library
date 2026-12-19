# SCC

```cpp
struct strongly_connected_components{
    vvi ans;
    vi scc;
    void dfs1(vvi &G, vi &t, vb &used,ll v){
        for(auto u : G[v]){
            if(used[u]) continue;
            used[u] = true;
            dfs1(G, t, used, u);
        }
        t.push_back(v);
    }
    void dfs2(vvi &E, vb &used2, int v){
        ans.back().push_back(v);
        for(auto u : E[v]){
            if(used2[u]) continue;
            used2[u] = true;
            dfs2(E, used2, u);
        }
    }
    strongly_connected_components(vvi &G){
        int n = G.size();
        vvi g(n);
        rep(i,n){
            for (int j : G[i]){
                g[j].push_back(i);
            }
        }
        vi t;
        vb used(n,false);
        rep(i,n){
            if(used[i]) continue;
            used[i] = true;
            dfs1(G, t, used, i);
        }
        reverse(all(t));
        vb used2(n,false);
        scc = vi(n);
        int cnt = 0;
        rep(i,n){
            if(used2[t[i]]) continue;
            used2[t[i]] = true;
            ans.push_back(vi());
            dfs2(g, used2, t[i]);
            for (int j : ans.back()){
                scc[j] = cnt;
            }
            ++cnt;
        }
    }
    int operator [](int k){
        return scc[k];
    }
    int size(){
        return ans.size();
    }
};
```
