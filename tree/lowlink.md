# Lowlink

```cpp
struct low_link{
    ll n;
    vvi g;
    vi used,ord,low;
    vi arti;
    vector<p> bridge;
    low_link(vvi g_):g(g_){
        n = g.size();
    }
    void calc(){
        used.assign(n,0);
        ord.assign(n,0);
        low.assign(n,0);
        ll k = 0;
        rep(i,n){
            if(used[i]) continue;
            dfs(i,k,-1);
        }
    }
    void dfs(ll v,ll &k,ll par){
        used[v] = true;
        ord[v] = k++;
        low[v] = ord[v];
        bool flag = false;
        ll cnt = 0;
        for(auto u:g[v]){
            if(!used[u]){
                cnt++;
                dfs(u,k,v);
                low[v] = min(low[v],low[u]);
                if(par != -1) {
                    flag |= (ord[v]<=low[u]);
                }
                if(ord[v]<low[u]) bridge.push_back(p(v,u));
            }else if(u != par){
                low[v] = min(low[v],ord[u]);
            }
        }
        flag |= (par == -1 && 1<cnt);
        if(flag)arti.push_back(v);
        return ;
    }
};
```
