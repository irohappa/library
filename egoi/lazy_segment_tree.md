# Lazy Segment Tree

済み

```cpp
struct lazy_segment_tree{
    ll n = 1,dinf,linf;
    vi da,la;
    lazy_segment_tree(vi d,ll din,ll lin):dinf(din),linf(lin){
        while(n<=d.size()) n*=2;
        da.assign(n*2,dinf);
        la.assign(n*2,linf);
        rep(i,d.size()) da[i+n] = d[i];
        for(ll i = n-1;i>=1;--i) da[i] = com(da[i*2],da[i*2+1]); 
    }
    ll com(ll x,ll y){
        return max(x,y);
    }
    void f(ll &x,ll y){
        x += y;
    }
    void eval(ll i){
        if(la[i] == linf) return;
        if(i<n){
            f(la[i*2],la[i]);
            f(la[i*2+1],la[i]);
        }
        f(da[i],la[i]);
        la[i] = linf;
    }
    void add(ll a,ll b,ll x,ll i = 1,ll l = 0,ll r = -1){
        if(r<0) r = n;
        if(r<=a || b<=l) return;
        eval(i);
        if(a<=l && r<=b){
            f(la[i],x);
            eval(i);
            return;
        }
        add(a,b,x,i*2,l,(l+r)/2);
        add(a,b,x,i*2+1,(l+r)/2,r);
        da[i] = com(da[i*2],da[i*2+1]);
    }
    ll q(ll a,ll b,ll i = 1,ll l = 0,ll r = -1){
        if(r<0) r = n;
        if(r<=a || b<=l) return dinf;
        eval(i);
        if(a<=l && r<=b){
            return da[i];
        }
        ll vl = q(a,b,i*2,l,(l+r)/2);
        ll vr = q(a,b,i*2+1,(l+r)/2,r);
        return com(vl,vr);
    }
    bool is_lower(ll x,ll y){
        return x<=y;
    }
    ll look_left(ll right,ll x,ll i = 1,ll l = 0,ll r = -1){
        if(r<0) r = n,++right;
        eval(i);
        if(is_lower(da[i],x) || right<=l) return l-1;
        if(n<=i) return l;
        ll vr = look_left(right,x,i*2+1,(l+r)/2,r);
        if(vr == (l+r)/2-1) return look_left(right,x,i*2,l,(l+r)/2);
        return vr;
    }
    ll look_right(ll left,ll x,ll i = 1,ll l = 0,ll r = -1){
        if(r<0) r = n;
        eval(i);
        if(is_lower(da[i],x) || r<=left) return r;
        if(n<=i) return l;
        ll vl = look_right(left,x,i*2,l,(l+r)/2);
        if(vl == (l+r)/2) return look_right(left,x,i*2+1,(l+r)/2,r);
        return vl;
    }
};
```

[https://atcoder.jp/contests/joi2016ho/tasks/joi2016ho\_e](https://atcoder.jp/contests/joi2016ho/tasks/joi2016ho_e)
