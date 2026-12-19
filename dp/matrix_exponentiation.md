# Matrix Exponentiation

```cpp
void chmod(ll &x,ll y){
	x = (x+y+mod)%mod;
	return;
}
vvi mul(vvi a,vvi b){
	vvi c(a.size(),vi(b[0].size()));
	rep(i,a.size()){
		rep(k,b.size()){
			rep(j,b[0].size()){
				chmod(c[i][j],a[i][k]*b[k][j]); 
			}
		}
	}
	return c;
}

vvi pow(vvi a,ll n){
	vvi b(a.size(),vi(a.size()));
	rep(i,a.size()) b[i][i] = 1;
	while(n){
		if(n&1) b = mul(b,a);
		a = mul(a,a);
		n >>= 1;
	}
	return b;
}
```

[https://atarimae.biz/archives/23930](https://atarimae.biz/archives/23930)
