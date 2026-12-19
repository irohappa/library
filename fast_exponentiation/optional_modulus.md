# Optional Modulus

```cpp
ll modpow(ll n,ll m,ll MOD){
    ll res = 1;
    while (m) {
        if (m & 1) res = res * n % MOD;
        n = n * n % MOD;
        m /= 2;
    }
    return res;
}
```
