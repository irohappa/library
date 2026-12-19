//[l,r)　0-index
struct Mo{
    ll n,q,si,l = 0,r = 0,sum = 0;
    vi c,ans,cnt;
    vector<tuple<ll,ll,ll,ll>> mo;
    Mo(vi C,vp lr,ll sq):c(C){
        si = sq;
        n = C.size();
        q = lr.size();
        ans.resize(q);
        cnt.resize(n,0);
        mo.resize(q);
        rep(i,q){
            ll x = lr[i].first/si;
            if(x%2 == 1) lr[i].second *= -1;
            mo[i] = {x,lr[i].second,lr[i].first,i};
        }
        sort(all(mo));
        rep(i,q){
            ll x,L,R,id;
            tie(x,R,L,id) = mo[i];
            R = abs(R);
            while(r < R) insert_data(r++);
            while(L < l) insert_data(--l);
            while(R < r) delete_data(--r);
            while(l < L) delete_data(l++);
            //cout<<L<<" "<<R<<" "<<cnt<<endl;
            ans[id] = sum;
        }
    }
    vi sol(){
        return ans;
    }
    void insert_data(ll i){
        if(cnt[c[i]]%2 == 1) ++sum;
        ++cnt[c[i]];
    }
    void delete_data(ll i){
        if(cnt[c[i]]%2 == 0) --sum;
        --cnt[c[i]];
    }
};
