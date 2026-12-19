struct binary_indexed_tree{
    ll n;
    vi da;
    binary_indexed_tree(ll m):n(m){
        da.resize(n+1,0);
    }
    void ch(ll &x,ll y){
        x = (x+y);
    }
    void add(ll i,ll x){
        ++i;
        while(i <= n){
            ch(da[i],x);
            i += i&-i;
        }
    }
    ll sum(ll i){
        ++i;
        ll res = 0;
        while(i>0){
            ch(res,da[i]);
            i -= i&-i;
        }
        return res;
    }
    ll lower_bound(ll x){
        if(sum(n-1)<x) return n;
        ll i = 0,r = 1;
        while(r<n) r *= 2;
        for(ll len = r;len>0;len /= 2){
            if(i+len<n && da[i+len]<x){
                i += len;
                x -= da[i];
            }
        }
        return i;
    }
};
