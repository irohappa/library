struct segment_tree{
    ll n = 1,dinf;
    vi dat;
    segment_tree(vi d,ll din):dinf(din){
        while(n<=d.size()) n*= 2;
        dat.assign(n*2,dinf);
        rep(i,d.size()) dat[i+n] = d[i];
        for(ll i = n-1;i>=1;--i) dat[i] = com(dat[i*2],dat[i*2+1]);
    }
    ll com(ll x,ll y){
        return max(x,y);
    }
    void add(ll i,ll x){
        i += n;
        dat[i] += x;
        while(true){
            i /= 2;
            if(i == 0) break;
            dat[i] = com(dat[i*2],dat[i*2+1]);
        }
    }
    ll q(ll a,ll b,ll i = 1,ll l = 0,ll r = -1){
        if(r<0) r = n;
        if(r<=a || b<=l) return dinf;
        if(a<=l && r<=b) return dat[i];
        ll dl = q(a,b,i*2,l,(l+r)/2);
        ll dr = q(a,b,i*2+1,(l+r)/2,r);
        return com(dl,dr);
    }
    ll q2(ll l,ll r){
        l += n;r += n;
        ll res = dinf;
        while(l<r){
            if(l&1) res = com(res,dat[l++]);
            if(r&1) res = com(res,dat[--r]);
            l /= 2;
            r /= 2;
        }
        return res;
    }
    bool is_lower(ll x,ll y){
        return (x<=y);
    }
    //(-inf, right] inside (-inf, right+1)
    ll look_left(ll right,ll x,ll i = 1,ll l = 0,ll r = -1){
        if(r<0) r = n,++right;
        if(is_lower(dat[i],x) || right<=l) return l-1;
        if(n <= i) return l;
        ll vr = look_left(right,x,i*2+1,(l+r)/2,r);
        if(vr == (l+r)/2-1) return look_left(right,x,i*2,l,(l+r)/2);
        return vr;
    }
    //[left, inf)
    ll look_right(ll left,ll x,ll i = 1,ll l = 0,ll r = -1){
        if(r<0) r = n;
        if(is_lower(dat[i],x) || r<=left) return r;
        if(n <= i) return l;
        ll vl = look_right(left,x,i*2,l,(l+r)/2);
        if(vl == (l+r)/2) return look_right(left,x,i*2+1,(l+r)/2,r);
        return vl;
    }
};
