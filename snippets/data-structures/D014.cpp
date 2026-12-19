template<typename T>
struct lazy_segment_tree{
    //0-index→1-index
    ll n;
    vector<T> dat,lazy;
    T valinf, lazyinf;
    lazy_segment_tree(vector<T> X, T valINF, T lazyINF) : valinf(valINF),lazyinf(lazyINF){
        n = 1;
        while(n <= X.size()) n *= 2;
        dat.resize(n*2,valinf);
        lazy.resize(n*2,lazyinf);
        rep(i,X.size()) dat[i+n] = X[i];
        for(ll i = n-1; i>= 1; --i) dat[i] = f(dat[i*2], dat[i*2+1]);
    }
    void eval(ll i){
        if(lazy[i] == lazyinf) return;
        addition(dat[i],lazy[i]);
        if(i < n){
            //lazy[i] /= 2;
            addition(lazy[i*2],lazy[i]);
            addition(lazy[i*2+1],lazy[i]);
        }
        lazy[i] = lazyinf;
    }
    // compare
    T f(T x, T y){
        return min(x,y);
    }
    void addition(T &x, T y){
        x = y;
    }
    void add(ll l, ll r, T val){
        ++l;
        ++r;
        add(l,r,val,1,n+1,1);
    }
    // add(a,b,xx,xx,0);
    // a,b 0-index
    void add(ll a,ll b,T val,ll l,ll r,ll i){
        eval(i);
        if(b<=l || r<=a) return;
        if(a<=l && r<=b){
            T x = val;
            //x *= r-l;
            addition(lazy[i],x);
            eval(i);
        } else{
            add(a,b,val,l,(l+r)/2,i*2);
            add(a,b,val,(l+r)/2,r,i*2+1);
            dat[i] = f(dat[i*2] , dat[i*2+1]);
        }
    }
    //[a,b),[l,r)
    //q(a,b,1,n+1,1),q(a,b,xx,xx,0);
    T q(ll a,ll b,ll l,ll r,ll i){
        //範囲外
        if(r<=a || b<=l) return valinf;
        //遅延評価
        eval(i);
        //完全に含む
        if(a<=l && r<=b) return dat[i];
        T nr = q(a,b,l,(l+r)/2,i*2);
        T nl = q(a,b,(r+l)/2,r,i*2+1);
        return f(nr,nl);
    }
    T q(ll l,ll r){
        return q(l+1,r+1,1,n+1,1);
    }
};
