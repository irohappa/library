# Binary Indexed Tree

- [Inversion Count](inversion_count.md)

```cpp
template<typename T>
struct binary_indexed_tree{
	//0-index→1-index
	//i -= i& -i , i = i & (i-1)
	ll n;
    vector<T> bit;
    binary_indexed_tree(ll N):n(N) {
		bit.resize(n+3);
	}
	void addition(T &x, T y){
		x = (x + y);
		return;
	}
    void add(int i,T x){
        ++i;
        while(i<=n){
			addition(bit[i],x);
            i += i&-i;
        }
    }
    T sum(ll i){
        ++i;
        T s = 0;
        while (i>0){
			addition(s,bit[i]);
            i -= i&-i;
        }
        return s;
    }
    ll lower_bound(T w){
		if(sum(n-1)<w) return -1;
        ll x = 0,r = 1;
        while(r < n) r = r << 1;
        for(ll len = r; len > 0; len = len >> 1){
            if(x + len < n && bit[x + len] < w){
                w -= bit[x + len];
                x += len;
            }
        }
        return x;
    }
};
```
