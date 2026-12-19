# Convolution And NTT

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
ll modinv(ll a){
    return modpow(a,mod-2);
}
vi Numver_Theoretic_Transform(vi a,bool flag){
    ll n = a.size();
    ll r = 3;
    if(flag) r = modinv(r);
    vi b(n);
    for(ll i = n/2; i > 0; i /= 2){
        ll z = modpow(r,(mod-1)/(n/i));
        ll z2 = 1;
        for(ll j = 0; j < n; j += i*2){
            for(ll k = 0; k < i; ++k){
                a[i+j+k] *= z2;
                a[i+j+k] %= mod;
                b[j/2+k] = (a[j+k] + a[i+j+k]) %mod;
                b[n/2 + j/2 + k] = (a[j+k] - a[i+j+k] + mod) % mod;
            }
            z2 = z2 * z % mod;
        }
        swap(a,b);
    }
    if(flag){
        ll ninv = modinv(n);
        rep(i,n) a[i] = a[i] * ninv % mod;
    }
    return a;
}
vi convolution(vi a,vi b){
    ll deg = a.size() + b.size() - 1;
    ll n = 1;
    while(n < deg) n *= 2;
    a.resize(n);
    b.resize(n);
    a = Numver_Theoretic_Transform(a,false);
    b = Numver_Theoretic_Transform(b,false);
    vi ans(n);
    rep(i,n) ans[i] = a[i] * b[i] % mod;
    ans = Numver_Theoretic_Transform(ans,true);
    return ans;
}
```
