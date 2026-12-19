void dfs(int pre,int v,vvi &g,vi &dist){
    for(auto u:g[v]){
        if(pre == u) continue;
        dist[u] = dist[v]+1;
        dfs(v,u,g,dist);
    }
    return;
}
