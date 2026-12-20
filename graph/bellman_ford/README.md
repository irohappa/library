# Bellman–Ford 法

負の重みを持つ辺があっても使える。負閉路とは、辺の重みの合計が負になる閉路のこと。

- [単一始点最短路](code.md) の `shortest_path(x)` は、始点 x からの最短距離を返す。到達不能なら `inf`、負閉路を経由して到達できるなら `-inf`。
- [負閉路検出](negative_cycle_detection.md) の `find_negative_cycle()` はグラフ全体、`find_negative_cycle(x)` は始点 x から到達できる範囲に負閉路があるかを返す。

どちらも頂点数 n、辺数 m に対して時間 O(n(n + m))、追加領域 O(n)。辺の重みの絶対値の最大を W として `n × W < inf` を満たす範囲で使う。非負辺だけなら [Dijkstra 法](../dijkstra.md) が使える。
