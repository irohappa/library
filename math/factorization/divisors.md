# Divisors

```cpp
vi yakusuu(ll n){
    vi ds;
    for(ll i = 1;i*i <= n;++i){
        if(n%i) continue;
        ds.push_back(i);
        if(i*i != n) ds.push_back(n/i);
    }
    sort(all(ds));
    return ds;
}
```
