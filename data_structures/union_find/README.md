# Union Find

- [Two Dimensional](two_dimensional.md)
- [Weighted](weighted.md)
- [Partially Persistent](partially_persistent.md)
- [Undo](undo.md)

```cpp
struct Union_Find{

    vi par,rank,Size;
    Union_Find(int n) : par(n,-1),rank(n,0),Size(n,1) {}
    int root(int x){
        if(par[x] == -1) return x;
        return par[x] = root(par[x]);
    }
    bool issame(int x,int y){
        return root(x) == root(y);
    }
    bool unite(int x,int y){
        int rx = root(x),ry = root(y);
        if(rx == ry) return false;
        if(rank[ry] > rank[rx]) swap(rx,ry);
        if(rank[rx] == rank[ry]) ++rank[rx];
        par[ry] = rx;
        Size[rx] += Size[ry];
        return true;
    }
    ll size(int x){
      return Size[root(x)];
    }
};
```
