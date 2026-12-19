# Subsequence

[https://qiita.com/drken/items/a207e5ae3ea2cf17f4bd#0-はじめに-----部分文字列とは](https://qiita.com/drken/items/a207e5ae3ea2cf17f4bd#0-%E3%81%AF%E3%81%98%E3%82%81%E3%81%AB-----%E9%83%A8%E5%88%86%E6%96%87%E5%AD%97%E5%88%97%E3%81%A8%E3%81%AF)

```cpp
//i文字見て　+1する
vvi calcnext(string &S){
    ll n = S.size();
    vvi res(n+1,vi(26,n));
    for(ll i = n-1; i>=0; --i){
        if(i+1<n) res[i+1][S[i+1]-'a'] = i+1;
        rep(j,27) res[i][j] = res[i+1][j];
       
        if(!i) res[i][S[i]-'a'] = i;
    }
    return res;
}
```

```cpp
// i文字目から
vvi calcnext(string &S){
    ll n = S.size();
    vvi res(n+1,vi(26,n));
    for(ll i = n-1; i>=0; --i){
        rep(j,27) res[i][j] = res[i+1][j];
        if(i+1<n) res[i][S[i+1]-'a'] = i+1;
        //if(!i) res[i][S[i]-'a'] = i;
    }
    return res;
}
```
