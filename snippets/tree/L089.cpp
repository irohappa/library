void dfs(int pre,int v,vvi &g,vi &dist,ll &t, vi &in,vi &out){
    in[v] = t++;
    for(auto u:g[v]){
        if(pre == u) continue;
        dist[u] = dist[v]+1;
        dfs(v,u,g,dist,t,in,out);
    }
    out[v] = t++;
    return;
}
