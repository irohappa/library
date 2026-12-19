struct Potential_Union_Find{

    vi par,rank,size,weight;
    Potential_Union_Find(int n) : par(n,-1),rank(n,0),size(n,1),weight(n,0) {}
    ll root(ll x){
        if(par[x] == -1) return x;
        ll r = root(par[x]);
        weight[x] += weight[par[x]];
        return par[x] = r;
    }
    bool issame(ll x,ll y){
        return root(x) == root(y);
    }
    void unite(ll x,ll y,ll W){
        W += w(x); W -= w(y);
        ll rx = root(x),ry = root(y);
        if(rx == ry) return;
        if(rank[ry] > rank[rx]) {swap(rx,ry); W *= -1;}
        if(rank[rx] == rank[ry]) ++rank[rx];
        par[ry] = rx;
        size[rx] += size[ry];
        weight[ry] = W;
        return ;
    }
    ll w(ll x){
        root(x);
        return weight[x];
    }
    ll diff(ll x,ll y){
        return w(y) - w(x);
    }
    ll s(ll x){
      return size[root(x)];
    }
};
