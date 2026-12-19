# Prime Factorization

```cpp
map<ll,ll> innsuubunnkai(ll x){
	map<ll,ll> num;
	for(ll i = 2;i*i<=x;++i){
		while(x%i == 0){
			x /= i;
			num[i]++;
		}
	}
	if(x != 1) num[x]++;
	return num;
}
```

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
