# Centroid Decomposition

## 使い方

頂点を取り除いたとき、残る各連結成分の頂点数が元の半分以下になる頂点を重心とする。重心を根にして、残った各成分でも同じ操作を繰り返す。

[デフォルト](../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`vvi` を使う。`g` は頂点番号が 0 始まりの空でない無向木の隣接リスト。

```cpp
vvi g = {{1},{0,2},{1,3},{2}};
vi par = centroid_decomposition(g); // {2,0,-1,2}
```

`par[v]` は重心分解でできた木での親。根だけが `-1` になる。重心が 2 つあるときは、その成分の探索開始点から遠い方を選ぶ。

## 計算量

時間 $O(n\log n)$、追加領域 $O(n)$。成分内は配列を使って反復でたどる。再帰は重心で分けるときだけで、深さは $O(\log n)$。

## コード

```cpp
vi centroid_decomposition(const vvi &g){
    ll n = g.size();
    vi par(n,-1),pre(n),si(n);
    vector<bool> used(n,false);
    auto dfs = [&](auto dfs,ll s,ll p = -1)->void{
        vi id = {s};
        pre[s] = -1;
        for(ll i = 0; i < (ll)id.size(); ++i){
            ll v = id[i];
            si[v] = 1;
            for(auto u:g[v]){
                if(u == pre[v] || used[u]) continue;
                pre[u] = v;
                id.push_back(u);
            }
        }

        // ぎりぎり半分を攻めたい
        // 子から親へ集計し、部分木が初めて成分の半分以上になる頂点を選ぶ
        ll c = s;
        for(ll i = (ll)id.size()-1; i >= 0; --i){
            ll v = id[i];
            if(si[v] * 2 >= (ll)id.size()){
                c = v;
                break;
            }
            si[pre[v]] += si[v];
        }
        used[c] = true;
        par[c] = p;
        for(auto u:g[c]){
            if(used[u]) continue;
            dfs(dfs,u,c);
        }
    };
    dfs(dfs,0);
    return par;
}
```
