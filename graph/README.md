# Graph

## 最短路の選び方

| 求めたいもの | 辺のコスト | 手法 |
| --- | --- | --- |
| 1 つの始点からの最小辺数 | すべて 1 | [BFS](bfs/) |
| 1 つの始点からの最短距離 | 0 または 1 | [Zero One BFS](zero_one_bfs.md) |
| 1 つの始点からの最短距離 | 非負 | [Dijkstra](dijkstra.md) |
| 1 つの始点からの最短距離、または負閉路の検出 | 負辺も可 | [Bellman–Ford](bellman_ford/) |
| 全頂点対の最短距離 | 負辺も可 | [Floyd Warshall](floyd_warshall.md) |

重み付き隣接リストは `vvp g(n)` とし、辺 v → u を `g[v].push_back(pa(c,u))` の順で入れる。Floyd Warshall は距離行列を使う。

## 探索とグラフの構造

- [DFS](dfs/) で深さ優先にたどる。
- [SCC](scc.md) で有向グラフを強連結成分に分ける。
- [Topological Sort](topological_sort.md) で有向非巡回グラフを辺の向きに沿って並べる。
- [Online Bridge](online_bridge.md) で無向グラフに辺を追加しながら橋の本数を求める。
