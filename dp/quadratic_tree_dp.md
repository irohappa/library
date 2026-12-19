# Quadratic Tree DP

```cpp
vi convolution(vi a,vi b){
    ll n = a.size(),m = b.size();
    vi ans(n+m-1);
    rep(i,n) rep(j,m){
        ans[i+j] += a[i] * b[j];
        ans[i+j] %= mod;
    }
    return ans;
}
vi operator +(vi a,vi b){
    assert(a.size() == b.size());
    ll n = a.size();
    vi ans(n);
    rep(i,n) ans[i] = (a[i]+b[i])%mod;
    return ans;
}
vi operator - (vi a,vi b){
    assert(a.size() == b.size());
    ll n = a.size();
    vi ans(n);
    rep(i,n) ans[i] = (a[i]-b[i]+mod)%mod;
    return ans;
}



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
    vi p(n,-1),bfs;
    vvi c(n);
    queue<ll> q;
    q.push(0);
    while(!q.empty()){
        ll v = q.front();
        q.pop();
        bfs.push_back(v);
        for(auto u:g[v]){
            if(u == p[v]) continue;
            p[u] = v;
            c[v].push_back(u);
            q.push(u);
        }
    }
    reverse(all(bfs));
    vvvi dp(3,vvi(n));
    for(auto v:bfs){
        
    }
}
```

[https://atcoder.jp/contests/abc207/tasks/abc207\_f](https://atcoder.jp/contests/abc207/tasks/abc207_f)
