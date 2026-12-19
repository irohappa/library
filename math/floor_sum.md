# Floor Sum

```cpp
vector<pair<ll, pair<ll,ll>>> quotient_ranges(ll N){
    vector<pair<ll, pair<ll,ll>>> ans;
    /*for (ll i = 1; i * i <= N; i++){
        ans.push_back(make_pair(N / i, make_pair(i, i)));
    }
    for (ll i = N / ((ll) sqrt(N) + 1); i >= 1; i--){
        ans.push_back(make_pair(i, make_pair(N / (i + 1) + 1, N / i)));
    }*/
    for(ll l = 1;l<=N;++l){
		ll k = N/l;
		ll r = N/k;
		ans.push_back(make_pair(k,make_pair(l,r)));
		l = r;
	}
    return ans;
}
```

[https://atcoder.jp/contests/abc230/submissions/38101422](https://atcoder.jp/contests/abc230/submissions/38101422)

[https://atcoder.jp/contests/abc132/tasks/abc132\_f](https://atcoder.jp/contests/abc132/tasks/abc132_f)
