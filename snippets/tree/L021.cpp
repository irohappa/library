int main(){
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
    vi par(n,-1);
    vb used(n,false);
    vi si(n);
    auto dfs_sz = [&](auto dfs_sz,vi &id,ll v,ll pre = -1) -> void{
        id.push_back(v);
        si[v] = 1;
        for(auto u:g[v]){
            if(u == pre || used[u]) continue;
            dfs_sz(dfs_sz,id,u,v);
            si[v] += si[u];
        }
    };
    auto dfs = [&](auto dfs,ll s,ll u = -1) -> void{
        vi id;
        dfs_sz(dfs_sz,id,s);
        ll c = -1;
        for(auto v:id){
            if(si[v] * 2 >= si[s]){
                bool ok = true;
                for(auto w:g[v]){
                    if(used[w])continue;
                    if(si[w] < si[v] && si[w] *2 >= si[s]){
                        // ぎりぎり半分を攻めたい
                        ok = false;
                    }
                }
                if(ok) c = v;
            }
        }
        used[c] = true;
        par[c] = u;
        for(auto v:g[c]){
            if(!used[v]) dfs(dfs,v,c);
        }
    };
    dfs(dfs,0);
}
