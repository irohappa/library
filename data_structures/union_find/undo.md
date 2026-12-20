# Undo

直前の `unite` を 1 回ずつ取り消せる Union Find。経路圧縮をせず、小さい連結成分の根を大きい方の根につなぐ。変更前の根 2 つの情報だけで元に戻せる。

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）の `solve()` の前にコードを、`solve()` の中に例を貼る。`#include <bits/stdc++.h>`、`using namespace std;`、型 `ll,vi,pa`、マクロ `rep`、例では出力関数 `o` を使う。頂点番号は 0 始まり。

```cpp
undo_Union_Find uf(4);
uf.unite(0,1);
uf.snapshot(); // 0 と 1 がつながった状態を基準にする
uf.unite(1,2);
bool ok = uf.unite(0,2);
o(ok); // 0 (すでに連結)
uf.undo(); // 直前の unite(0,2) だけ取り消す
o(uf.size(0)); // 3
uf.rollback();
o(uf.issame(0,1)); // 1
o(uf.issame(0,2)); // 0
```

- `root(x)` は代表頂点、`size(x)` は連結成分の頂点数、`issame(x,y)` は 2 頂点が連結かどうかを返す。
- `unite(x,y)` は併合したら `true`、すでに連結なら `false` を返す。どちらも履歴に 1 回分残る。
- `undo()` は最後の `unite` を取り消す。履歴が空なら何もしない。
- `snapshot()` は現在の連結状態を保ったまま履歴を消す。以前の基準には戻れない。
- `rollback()` は直近の `snapshot()` の状態に戻す。一度も `snapshot()` していなければ初期状態に戻す。

## 計算量

頂点数を $n$、履歴に残っている `unite` の回数を $k$ とする。

- 初期化は $O(n)$、全体の空間は $O(n+k)$。
- `root`、`size`、`issame`、`unite` は 1 回 $O(\log n)$。
- `undo` は $O(1)$、`snapshot` と `rollback` は $O(k+1)$。

## コード

```cpp
struct undo_Union_Find{
    vi par;
    stack<pa> history;

    undo_Union_Find(ll n) : par(n,-1){}

    ll root(ll x){
        if(par[x] < 0) return x;
        return root(par[x]);
    }
    bool issame(ll x,ll y){
        return root(x) == root(y);
    }
    bool unite(ll x,ll y){
        x = root(x),y = root(y);
        // すでに連結でも undo 1 回分を残す
        history.emplace(x,par[x]);
        history.emplace(y,par[y]);
        if(x == y) return false;
        if(par[x] > par[y]) swap(x,y);
        par[x] += par[y];
        par[y] = x;
        return true;
    }
    ll size(ll x){
        return -par[root(x)];
    }
    void undo(){
        if(history.empty()) return;
        rep(i,2){
            auto [x,p] = history.top();
            history.pop();
            par[x] = p;
        }
    }
    void snapshot(){
        while(!history.empty()) history.pop();
    }
    void rollback(){
        while(!history.empty()) undo();
    }
};
```
