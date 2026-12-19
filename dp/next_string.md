# Next String

```cpp
vvi calcnext(string &S){
    ll n = S.size();
    vvi res(n+1,vi(26,n));
    for(ll i = n-1; i>=0; --i){
        rep(j,27) res[i][j] = res[i+1][j];
        if(i+1<n) res[i][S[i+1]-'a'] = i+1;
        if(!i) res[i][S[i]-'a'] = i;
    }
    return res;
}
```
