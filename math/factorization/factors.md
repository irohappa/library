# Factors

```cpp
vi inssu(ll n){
    vi ps;
    for(ll i = 2;i*i <= n; ++i){
        if(n%i) continue;
        ps.push_back(i);
        while(n%i == 0) n/= i;
    }
    if(n != 1) ps.push_back(n);
    return ps;
}
```
