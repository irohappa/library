# Pow

```cpp
ll pl(ll n,ll m){
    ll res = 1;
    while (m) {
        if (m & 1) res = res * n;
        n = n * n;
        m /= 2;
    }
    return res;
}
```
