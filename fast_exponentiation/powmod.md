# Powmod

```cpp
ll modpow(ll n,ll m){
    ll res = 1;
    while (m) {
        if (m & 1) res = res * n % mod;
        n = n * n % mod;
        m /= 2;
    }
    return res;
}
```
