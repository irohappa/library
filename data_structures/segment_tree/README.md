# Segment Tree

- [ACL Segment Tree Template](acl_template.md)
- [Range Maximum (ACL)](range_max.md)
- [Minimum Identity](minimum_identity.md)
- [Maximum Identity](maximum_identity.md)
- [Old](old.md)
- [si](si.md)
- [Monoid](monoid.md)

```cpp
template<typename T>
struct segment_tree{
    ll n = 1;
    vector<T> d;
    T inf;
    segment_tree(vector<T> x,T inf_): inf(inf_){
        while(x.size() >= n) n *= 2;
        d.assign(n*2,inf);
        rep(i,x.size()) d[i+n] = x[i];
        for(ll i = n-1;i>0;--i) d[i] = compare(d[i*2],d[i*2+1]);
    }
    T compare(T x,T y){
        return max(x,y);
    }
    bool is_lower(T x,T y){
        return x < y;
    }
    void update(ll i,T x,bool up){
        i += n;
        if(up) d[i] = x;
        else d[i] += x;
        while(i > 0){
            i /= 2;
            d[i] = compare(d[i*2],d[i*2+1]);
        }
    }
    T q(ll l,ll r){
        T res = inf;
        l += n;
        r += n;
        while(l < r){
            if(l & 1) res = compare(res,d[l++]);
            if(r & 1) res = compare(res,d[--r]);
            l /= 2;
            r /= 2;
        }
        return res;
    }
    //[left, inf)
    ll look_right(ll left,T x,ll i = 1,ll l = 0,ll r = -1){
        if(r == -1) r = n;
        if(is_lower(d[i],x) || r<=left) return r;
        if(n <= i) return l;
        ll vl = look_right(left, x, i*2, l, (l+r)/2);
        if(vl == (l+r)/2) return look_right(left, x, i*2+1, (l+r)/2, r);
        return vl;
    }
    //(-inf, right] inside (-inf, right+1)
	//右固定
    ll look_left(ll right,T x,ll i = 1, ll l = 0,ll r = -1){
        if(r == -1) r = n, ++right;
        if(is_lower(d[i],x) || right <= l) return l-1;
        if(n <= i) return l;
        ll vr = look_left(right, x, i*2+1, (l+r)/2, r);
        if(vr == (l+r)/2-1) return look_left(right, x, i*2, l, (l+r)/2);
        return vr;
    }
};
```
