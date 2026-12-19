template<typename T>
struct segment_treeidmin{
    //0-index→1-index
    ll n;
    vector<T> dat,X;
    T inf,id;
    segment_treeidmin(vector<T> X_, T inf_) :X(X_), inf(inf_){
        n = 1;
        id = X.size();
        X.push_back(inf_);
        while(n <= X.size()) n *= 2;
        dat.resize(n*2,id);
        rep(i,X.size()) dat[i+n] = i;
        rrep(i,n-1) dat[i] = compare(dat[i*2], dat[i*2+1]);
    }
    // compareと初期値をいじる
    T compare(T x, T y){
        ll a = (X[x]<=X[y]?x:y);
        return a;
    }
    //X[index] = val;
    // isadd == true : add
    // else update
    void update(int index,T val,bool isadd){
        index += n;
        if(isadd) X[index] += val;
        else X[index] = val;
        while(index > 1){
            index /= 2;
            dat[index] = compare(dat[index*2],dat[index*2+1]);
        }
        return;
    }
    //[a,b),[l,r)
    //q(a,b,1,n+1,1),q(a,b,xx,xx,0);
    T q(ll a,ll b,ll l,ll r,ll x){
        //範囲外
        if(r<=a || b<=l) return id;
        //完全に含む
        if(a<=l && r<=b) return dat[x];
        T nr = q(a,b,l,(l+r)/2,x*2);
        T nl = q(a,b,(r+l)/2,r,x*2+1);
        return compare(nr,nl);
    }
    T q(ll l,ll r){
        ++l;
        ++r;
        return q(l,r,1,n+1,1);
    }
};
