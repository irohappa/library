# Partially Persistent

```cpp
struct unionfindforever{
    vi par,rank,time;
    vector<vector<pair<ll,ll>>> si;
    ll now = 0;
    unionfindforever(ll n):par(n,-1),rank(n,0),time(n,inf){
        si.resize(n);
        rep(i,n) si[i].push_back(pair<ll,ll>(0,1));
    }
    ll root(ll x,ll t){
        if(t < time[x]) return x;
        return root(par[x],t);
    }
    bool issame(ll x,ll y,ll t){
        return root(x,t) == root(y,t);
    }
    void unite(ll x,ll y){
        ++now;
        ll rx = root(x,now),ry = root(y,now);
        if(rx == ry) return;
        if(rank[ry] > rank[rx]) swap(rx,ry);
        if(rank[rx] == rank[ry]) ++rank[rx];
        si[rx].push_back(make_pair(now,size(rx,now) + size(ry,now)));
        par[ry] = rx;
        time[ry] = now;
    }
    ll size(ll x,ll t){
        x = root(x,t);
        ll ok = -1,ng = si[x].size();
        while(abs(ng - ok)>1){
            ll mid = (ok + ng) /2;
            if(si[x][mid].first<=t) ok = mid;
            else ng = mid;
        }
        return si[x][ok].second;
    }
};
```
