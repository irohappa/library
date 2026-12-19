void solve(){
    ll n;
    cin >> n;
    vi dist(n,inf);
    vvp g(n);
    rep(i,n-1){
        ll u,v,c;
        cin >> u >> v >> c;
        --u; --v;
        g[u].push_back(p(c,v));
        g[v].push_back(p(c,u));
    }

}
