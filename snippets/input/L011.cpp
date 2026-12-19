void solve(){
    ll n,m;
    cin >> n >> m;
    vi dist(n,inf);
    vvp g(n);
    rep(i,m){
        ll u,v,c;
        cin >> u >> v >> c;
        --u; --v;
        g[u].push_back(pa(c,v));
        g[v].push_back(pa(c,u));
    }

}
