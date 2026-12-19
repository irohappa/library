struct hakidashi{
    ll n;
    vi bases;
    hakidashi(ll n_){
        n = n_;
        bases.resize(n,0);
    }
    bool check(ll x){
        rep(i,n) if(x>>i&1) x ^= bases[i];
        if(x == 0) return false;
        rep(i,n) if(x>>i&1){
            bases[i] = x;
            /*
            rep(j,n) if(j != i && (bases[j]>>i&1)){
                bases[j] ^= x;
            }
            */
            return true;
        }
        return true;
    }
};
