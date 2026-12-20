# Two Dimensional

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）の `ll`、`vi`、`vvi`、`pa`、`vp`、`vvp`、`rep`、`o` を使う。下のコードを `solve` の前に、例を `solve` の中に貼る。[通常版](README.md) と構造体名が同じなので、使う方だけを貼る。

```cpp
Union_Find uf(2,3); // 2 行 3 列
pa v(0,0),u(0,1);
o(uf.unite(v,u)); // 1
uf.unite(0,1,1,1);
o(uf.unite(0,0,1,1)); // 0（すでに同じ集合）
o(uf.issame(0,0,1,2)); // 0
o(uf.root(v) == uf.root(1,1)); // 1
o(uf.siz(0,1)); // 3
o(uf.out(pa(-1,0))); // 1（範囲外）
```

座標は 0 始まりの (行,列)。最初はすべてのマスが別の集合に属し、隣接していても自動ではつながらない。`unite` は併合したときだけ `true` を返す。`out` 以外には範囲内の座標を渡す。

## 計算量

h 行 w 列の初期化と記憶領域は O(hw)。`out` は O(1)。ランクによる併合と経路圧縮を使い、`root`、`issame`、`unite`、`siz` は 1 回あたり償却 O(α(hw))。α は逆アッカーマン関数。

## コード

```cpp
struct Union_Find{
    ll h,w;
    vvp par;
    vvi rank,Size;
    Union_Find(ll h,ll w) : h(h),w(w),par(h),rank(h),Size(h){
        rep(i,h){
            par[i].resize(w,pa(-1,-1));
            rank[i].resize(w,0);
            Size[i].resize(w,1);
        }
    }
    bool out(pa x){
        return x.first < 0 || x.second < 0 || x.first >= h || x.second >= w;
    }
    pa root(pa x){
        if(par[x.first][x.second] == pa(-1,-1)) return x;
        return par[x.first][x.second] = root(par[x.first][x.second]);
    }
    bool issame(pa x,pa y){
        return root(x) == root(y);
    }
    bool unite(pa x,pa y){
        pa rx = root(x),ry = root(y);
        if(rx == ry) return false;
        if(rank[ry.first][ry.second] > rank[rx.first][rx.second]) swap(rx,ry);
        if(rank[rx.first][rx.second] == rank[ry.first][ry.second]) ++rank[rx.first][rx.second];
        par[ry.first][ry.second] = rx;
        Size[rx.first][rx.second] += Size[ry.first][ry.second];
        return true;
    }
    ll siz(pa x){
        pa r = root(x);
        return Size[r.first][r.second];
    }
    pa root(ll x,ll y){return root(pa(x,y));}
    bool issame(ll x,ll y,ll ax,ll ay){return issame(pa(x,y),pa(ax,ay));}
    bool unite(ll x,ll y,ll ax,ll ay){return unite(pa(x,y),pa(ax,ay));}
    ll siz(ll x,ll y){return siz(pa(x,y));}
};
```
