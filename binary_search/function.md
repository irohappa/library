# Function

```cpp
bool sol(ll m){
	return true;
}
ll tansaku(ll x,vi &a){
    ll l = -1,r = a.size();
    while( abs(r-l) >1){
        ll mid = (r+l) / 2;
		// ll mid = l + (r-l)/2;
        if(sol(mid)) l = mid;
        else r = mid;
	}
	return r;
}
```
