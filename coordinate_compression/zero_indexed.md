# Zero Indexed

```cpp
//0-index
void compression(vi &a){
	map<ll,ll> mp;
	rep(i,a.size()) mp[a[i]] = 0;
	ll cnt = 0;
	for(auto &t:mp) t.second = cnt++;
	rep(i,a.size()) a[i] = mp[a[i]];
}
```
