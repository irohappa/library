# 自分の競プロ C++ の書き方

一番癖が出るのは、グラフをたどる数行。木でもグリッドでも、今いる場所を `v`、次の候補を `u` と呼ぶ。進めない理由を先に `continue` で片づけて、最後に「進むときに何をするか」を書く。

[DFS](graph/dfs/lambda.md) と [Euler Tour](tree/euler_tour.md) に共通する形を、距離を求める例にするとこうなる。

```cpp
auto dfs = [&](auto dfs,ll v,ll pre = -1)->void{
    for(auto u:g[v]){
        if(u == pre) continue;
        dist[u] = dist[v] + 1;
        dfs(dfs,u,v);
    }
};
dfs(dfs,0);
```

根が 0 の木を想定。隣接リスト `g` と 0 で初期化した `dist` は外に置き、再帰のたびに変わる頂点と親だけを渡す。[グリッド BFS](graph/bfs/grid.md) でも、`point u = v;` から隣のマスを作り、範囲外・壁・距離が改善しない場合を順に弾いてから `q.push(u);` する。

## 名前は短く、役割が同じなら使い回す

| よく出る名前 | 読み方 |
| --- | --- |
| `n,m`、`h,w` | 頂点数と辺数、または高さと幅 |
| `g[v]`、`pre`、`par[v]` | 隣接先、再帰で渡す親、配列に記録した親 |
| `vc`、`uc` | [Dijkstra](graph/dijkstra.md) では、`v` までの距離候補と、`u` へ進む辺のコスト。足すと `vc+uc` |
| `l,r`、`now`、`ans` | [しゃくとり法](tricks/sliding_window.md) の左右の端、今の状態、累積した答え |

手続きの名前には日本語の読みも混ざる。二分探索は関数版でもラムダ版でも `tansaku`、判定は `sol`。ほかにも `shakutori`、`hantei`、ダイクストラの `daik` がある。

## 型とループは、データの形が一目で分かる長さにする

- [デフォルト](snippets/default.md) の整数は添字も含めて `ll` が基本。`vi` は `vector<ll>`。次元が増えると `vi → vvi → vvvi`、ペアなら `pa → vp → vvp` と読む。
- [グラフ](snippets/graph.md) は `vvi g(n);`、[重み付き](snippets/weighted_graph.md) は `vvp g(n);`。入力直後に `--u; --v;` して、重み付きでは **コストが先、行き先が後** の `pa(c,v)` を積む。Dijkstra でも `to.first` がコスト、`to.second` が行き先になる。
- 添字で回すときは `rep(i,n)`、要素をたどるときは `for(auto u:g[v])`。[木 DP](dp/quadratic_tree_dp.md) の畳み込みは `rep(i,n) rep(j,m){`、[ワーシャルフロイド](graph/floyd_warshall.md) は `rep(k,n) rep(i,n) rep(j,n) chmin(...);` と、ループの順番が横一列に並ぶ。
- 添字を増減するときは `++i`、`--i` のように前置が基本。`a[i++]` のように更新前の値を使うときは後置にする。
- [セグ木](data_structures/segment_tree/monoid.md) で親に上がるときなど、非負の添字を半分にするなら `l>>=1` より `l /= 2` 派。
- `ll n,m;` や `dfs(dfs,u,v);` のようにカンマの後を詰め、開始波括弧は同じ行に置くことが多い。代入は `dist[u] = dist[v] + 1;`、添字や引数は `dp[i+j]` や `rep(i,n-1)` のように詰める例がある。

## 問題ごとに変わる部分を小さく切り出す

[二分探索](binary_search/lambda.md) では `sol(mid)` に判定を任せ、`tansaku` には境界の更新だけを書く。グリッド BFS の壁判定は `skip(u)`、しゃくとり法の条件は `ch()`。どれも `[&]` で周囲の変数を使い、呼び出し側には判定の名前が残る。

一方、[LCA](tree/lca/README.md) は `struct tree` に `g,dp,par,dist` を持たせる。コンストラクタで深さや親を計算しておき、同じ木に何度も問い合わせられる形にしている。

## 貼ったあとに確認することをコードに残す

[デフォルト](snippets/default.md) の冒頭は「ACはこちらへ」の看板。末尾は `ll t = 1;` と `rep(t) solve();` で、その間に `// cin >> t; //マルチテストケースか確認` がある。問題を読んで切り替える行が、そのまま備忘録になっている。

出力にも版ごとの変化がある。[テンプレート履歴](templates/starter_history.md) の冒頭の版ではベクタを `[1, 2, 3]` と表示する。デフォルトでは同じ配列を `o(a)` なら `1 2 3`、`LOCAL` 時の `dbg(a)` なら行番号・式名つきで `[1, 2, 3]` と表示する。二次元配列のデバッグ出力はさらに行ごとに改行する。

## 似た断片を使うときの注意

- 大文字と小文字で大きさが違う。デフォルトでは `INF = (1ll << 29)`、`inf = INF*INF`。[LIS](tricks/lis.md) は前者、重み付きグラフの距離は後者を使っている。
- 二分探索は同じ `tansaku` でも、[ラムダ版](binary_search/lambda.md) は判定が真の側の `ok`、[関数版](binary_search/function.md) は偽の側の `r` を返す。欲しいのが最後の真か、最初の偽かを見て選ぶ。

このメモはライブラリに残っている複数の版から拾った傾向。入出力は `in` と `cin`、再帰は自己引数と `std::function` の両方がある。
