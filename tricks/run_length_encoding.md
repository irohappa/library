# Run Length Encoding

```cpp
vector<pair<ll,ll>> runlength(vi &a){
	vp r({pa(a[0],1)});
	ll si = 0;
	rep(i,1,a.size()){
		if(r[si].first == a[i]) ++r[si].second;
		else{
			++si;
			r.emplace_back(a[i],1);
		}
	}
	return r;
}
```

```cpp

vector<pair<char,ll>> runlength(string &a){
	vector<pair<char,ll>> r({pa(a[0],1)});
	ll si = 0;
	rep(i,1,a.size()){
		if(r[si].first == a[i]) ++r[si].second;
		else{
			++si;
			r.emplace_back(a[i],1);
		}
	}
	return r;
}
```
