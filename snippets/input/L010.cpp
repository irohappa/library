void solve(){
    ll n,m;
    cin >> n >> m;
    vvi g(n);
    rep(i,m){
        ll u,v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

}
