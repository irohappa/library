# Tree From Parents

```cpp
int main(){
	ll n;
	cin >> n;
    vvi g(n);
    rep(i,n-1){
        ll u,v = i+1;
        cin >> u;
        --u;
        g[u].push_back(v);
        g[v].push_back(u);
    }
}
```
