# Partially Persistent

## 使い方

最新の状態に辺を追加しながら、過去の連結判定と連結成分の大きさを調べる。頂点は 0 始まり。時刻 0 では全頂点が独立している。

[デフォルトのテンプレート](../../snippets/default.md)（C++20）の `#include <bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`vvp`（各頂点に `pa = pair<ll,ll>` の列を持つ）、`rep`、`sz`、`eb`、`fi`、`se` を使う。

```cpp
unionfindforever uf(4);
uf.unite(0,1); // 時刻 1
uf.unite(1,0); // 時刻 2。すでに連結でも時刻は進む
uf.unite(2,3); // 時刻 3
uf.unite(0,2); // 時刻 4

assert(uf.now == 4);
assert(!uf.issame(0,1,0));
assert(uf.issame(0,1,1));
assert(uf.size(0,2) == 2);
assert(uf.root(1,3) != uf.root(3,3));
assert(uf.size(3,3) == 2);
assert(uf.size(3,uf.now) == 4);
```

- `unite(x,y)` は最新の状態だけを更新する。時刻 t は `unite` を t 回呼び終えた直後を指す。
- `0 <= t <= uf.now` の範囲で、`root(x,t)` は代表元、`issame(x,y,t)` は連結かどうか、`size(x,t)` は x の属する成分の頂点数を返す。
- 過去の親をたどれるように経路圧縮はしない。`time[x]` は x が根でなくなった時刻で、根の間は -1。`si[x]` には根だった間の（時刻, サイズ）を記録する。

## 計算量

頂点数を n として初期化は O(n)。ランクで併合するので `root` と `issame` は O(log n)。`size` は根の履歴を二分探索して O(log n)。`unite` は履歴への追加を含めて償却 O(log n)。併合に成功するのは高々 n−1 回なので、履歴を含む空間は O(n)。

## コード

```cpp
struct unionfindforever{
    vi par,rank,time;
    vvp si;
    ll now = 0;

    unionfindforever(ll n):par(n,-1),rank(n,0),time(n,-1),si(n){
        rep(i,n) si[i].eb(0,1);
    }

    ll root(ll x,ll t) const{
        assert(0 <= t && t <= now);
        while(par[x] != -1 && time[x] <= t) x = par[x];
        return x;
    }

    bool issame(ll x,ll y,ll t) const{
        return root(x,t) == root(y,t);
    }

    void unite(ll x,ll y){
        ++now;
        ll rx = root(x,now),ry = root(y,now);
        if(rx == ry) return;
        if(rank[ry] > rank[rx]) swap(rx,ry);
        if(rank[rx] == rank[ry]) ++rank[rx];
        ll sum = si[rx].back().se + si[ry].back().se;
        si[rx].eb(now,sum);
        par[ry] = rx;
        time[ry] = now;
    }

    ll size(ll x,ll t) const{
        x = root(x,t);
        ll ok = 0,ng = sz(si[x]);
        while(ng-ok > 1){
            ll mid = (ok+ng)/2;
            if(si[x][mid].fi <= t) ok = mid;
            else ng = mid;
        }
        return si[x][ok].se;
    }
};
```
