# Two Dimensional

```cpp
struct Union_Find{
    ll h,w;
    vvp par;
    vvi rank,Size;
    Union_Find(ll h,ll w) : h(h),w(w),par(h),rank(h),Size(h) {
        rep(i,h) {
            par[i].resize(w,pa(-1,-1));
            rank[i].resize(w,0);
            Size[i].resize(w,1);
        }
    }
    bool out(pa x){
        if(x.first < 0 || x.second < 0 || x.first >= h || x.second >= w) return true;
        return false;
    }
    pa root(pa x){
        if(par[x.first][x.second] == pa(-1,-1)) return x;
        return par[x.first][x.second] = root(par[x.first][x.second]);
    }
    bool issame(pa x,pa y){
        return root(x) == root(y);
    }
    void unite(pa x,pa y){
        pa rx = root(x),ry = root(y);
        if(rx == ry) return;
        if(rank[ry.first][ry.second] > rank[rx.first][rx.second]) swap(rx,ry);
        if(rank[rx.first][rx.second] == rank[ry.first][ry.second]) ++rank[rx.first][rx.second];
        par[ry.first][ry.second] = rx;
        Size[rx.first][rx.second] += Size[ry.first][ry.second];
        return ;
    }
    ll siz(pa x){
      return Size[root(x).first][root(x).second];
    }
    pa root(ll x,ll y){return root(pa(x,y));}
    bool issame(ll x,ll y,ll ax,ll ay){return issame(pa(x,y),pa(ax,ay));}
    void unite(ll x,ll y,ll ax,ll ay){return unite(pa(x,y),pa(ax,ay));}
    ll siz(ll x,ll y){return siz(pa(x,y));}
};
```
