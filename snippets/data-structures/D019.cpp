template<typename T>
struct binary_indexed_tree_counter{
    //0-index→1-index
    //i -= i& -i , i = i & (i-1)
    ll n,cnt;
    vector<T> bit,a,b;
    binary_indexed_tree_counter(ll N,vector<T> a):n(N),a(a){
        cnt = 0;
        bit.resize(n+3);
        b.resize(n);
        rep(i,n){
            b[i] = i - sum(a[i]);
            add(a[i],1);
            cnt += b[i];
        }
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
        if(w <= 0) return 0;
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
