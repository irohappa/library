# Gaussian Elimination

- [Old](old.md)

```cpp
struct bitbase{
    ll k = 60;
    vi d;
    bitbase():d(k){}
    ll tomin(ll x){
        for(ll i = k-1;i >= 0; --i){
            if(x >> i & 1) x ^= d[i];
        }
        return x;
    }
    void add(ll x){
        x = tomin(x);
        if(!x) return;
        for(ll i = k-1;i >= 0; --i){
            if(x >> i & 1){
                rep(j,k) if(d[j] >> i & 1) d[j] ^= x;
                d[i] = x;
                return;
            }
        }
    }
    ll get(ll x){
        ll res = 0;
        rep(i,k) if(d[i]){
            if(x & 1) res ^= d[i];
            x /= 2;
        }
        return res;
    }
};
```
