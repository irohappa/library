# Lowlink

## 使い方

無向グラフで、取り除くと連結成分数が増える頂点（関節点）と辺（橋）を求める。
頂点は 0 始まり。各辺を両方向に 1 回ずつ追加する。非連結グラフ、多重辺、自己ループにも対応。

[デフォルトのテンプレート](../snippets/default.md)（C++20）を前提とする。
`#include <bits/stdc++.h>`、`using namespace std;`、型別名 `ll`、`vi`、`vvi`、`pa = pair<ll,ll>`、`vp = vector<pa>` と `rep(i,n)` を使う。使用例の出力には `o` を使う。

```cpp
vvi g(4);
auto add = [&](ll v,ll u){
    g[v].push_back(u);
    g[u].push_back(v);
};
add(0,1);
add(0,1); // 片方を消してもつながっている
add(1,2); // 頂点 3 は孤立

low_link lk(g);
lk.calc();
o(lk.arti); // 1
for(auto [v,u]:lk.bridge) o(v,u); // 1 2
```

- `calc()` のたびに結果を作り直す。グラフは構築時にコピーされる。
- `arti` は関節点の一覧、`bridge` は橋の一覧。橋は DFS 木の (親, 子) の順で格納し、どちらの一覧も未ソート。
- `ord[v]` は DFS の訪問順。`low[v]` は DFS 木で子孫へ 0 本以上進み、後退辺を高々 1 本使って到達できる最小の訪問順。

## 計算量

頂点数を $N$、辺数を $M$ とすると、構築と `calc()` はそれぞれ $O(N+M)$ 時間。グラフのコピーに $O(N+M)$、それ以外に $O(N)$ の空間を使う。

## コード

```cpp
struct low_link{
    ll n;
    vvi g;
    vi ord,low,arti;
    vp bridge;

    low_link(const vvi &g_):n(g_.size()),g(g_){}

    void calc(){
        ord.assign(n,-1);
        low.assign(n,0);
        arti.clear();
        bridge.clear();
        vi par(n,-1),idx(n),cnt(n),skip(n),cut(n);
        vi st;
        ll k = 0;
        rep(root,n){
            if(ord[root] != -1) continue;
            ord[root] = low[root] = k++;
            st.push_back(root);
            while(!st.empty()){
                ll v = st.back();
                ll pre = par[v];
                if(idx[v] < (ll)g[v].size()){
                    ll u = g[v][idx[v]++];
                    // 親への辺は来た 1 本だけ飛ばす
                    if(u == pre && !skip[v]){
                        skip[v] = 1;
                        continue;
                    }
                    if(ord[u] != -1){
                        low[v] = min(low[v],ord[u]);
                        continue;
                    }
                    cnt[v]++;
                    par[u] = v;
                    ord[u] = low[u] = k++;
                    st.push_back(u);
                    continue;
                }

                // v の部分木を探索し終えたので親に戻る
                st.pop_back();
                if(pre == -1){
                    if(cnt[v] >= 2) arti.push_back(v);
                    continue;
                }
                if(cut[v]) arti.push_back(v);
                low[pre] = min(low[pre],low[v]);
                if(ord[pre] <= low[v]) cut[pre] = 1;
                if(ord[pre] < low[v]) bridge.push_back(pa(pre,v));
            }
        }
    }
};
```
