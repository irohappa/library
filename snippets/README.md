# 競技プログラミング用スニペット

テンプレートの型やマクロ、ACL に依存する断片を含みます。単体での動作は未検証です。

## compression

- [L077 座圧 / 0-index](compression/L077.cpp)
- [L079 座圧 / 1-index](compression/L079.cpp)

## data-structures

- [L096 区間をsetで](data-structures/L096.cpp)（[drken さんの実装](https://github.com/drken1215/algorithm/tree/master/DataStructureSegment)）
- [D001 graph / graph](data-structures/D001.cpp)
- [D002 graph / graph cost](data-structures/D002.cpp)
- [D003 Union Find / 2次元](data-structures/D003.cpp)
- [D004 Union Find / 重さあり potential Union Find](data-structures/D004.cpp)
- [D005 Union Find / 部分永続](data-structures/D005.cpp)
- [D006 Union Find / undo unionfind](data-structures/D006.cpp)
- [D007 Union Find](data-structures/D007.cpp)
- [D008 Segment Tree / id min](data-structures/D008.cpp)
- [D009 Segment Tree / id max](data-structures/D009.cpp)
- [D010 Segment Tree / 過去](data-structures/D010.cpp)
- [D011 Segment Tree / si](data-structures/D011.cpp)
- [D012 Segment Tree / モノイド](data-structures/D012.cpp)
- [D013 Segment Tree](data-structures/D013.cpp)
- [D014 Lazy Segment Tree val](data-structures/D014.cpp)
- [D015 Lazy Segment Tree si　モノイド / raq rmq](data-structures/D015.cpp)
- [D016 Lazy Segment Tree si　モノイド / raq rsq](data-structures/D016.cpp)
- [D017 Lazy Segment Tree si　モノイド / ex](data-structures/D017.cpp)
- [D018 Lazy Segment Tree si　モノイド](data-structures/D018.cpp)
- [D019 Binary Indexed Tree / 転倒数 or 反転数](data-structures/D019.cpp)
- [D020 Binary Indexed Tree](data-structures/D020.cpp)
- [D021 永続segtree](data-structures/D021.cpp)
- [D022 Wavelet Matrix](data-structures/D022.cpp)
- [D024 その他 / Run Length 圧縮](data-structures/D024.cpp)
- [D025 その他 / Suffix Array](data-structures/D025.cpp)
- [D026 その他 / goodset](data-structures/D026.cpp)

## dp

- [L051 DP / 次の文字列](dp/L051.cpp)
- [L052 DP / 累乗行列](dp/L052.cpp)
- [L053 DP / 2乗の木DP](dp/L053.cpp)
- [L080 DP / 部分列](dp/L080.cpp)（[参考記事](https://qiita.com/drken/items/a207e5ae3ea2cf17f4bd)）
- [L081 DP / 部分列](dp/L081.cpp)（[参考記事](https://qiita.com/drken/items/a207e5ae3ea2cf17f4bd)）

## egoi

- [L109 まとめ for EGOI / unionfind　済み](egoi/L109.cpp)
- [L110 まとめ for EGOI / segment_tree 済み](egoi/L110.cpp)
- [L111 まとめ for EGOI / binary　済み](egoi/L111.cpp)
- [L112 まとめ for EGOI / lazy_segment_ tree　済み](egoi/L112.cpp)
- [L114 まとめ for EGOI / tem](egoi/L114.cpp)

## flow

- [L014 maxflow](flow/L014.cpp)
- [F001 Flow](flow/F001.cpp)
- [F002 2部グラフ最小点被覆](flow/F002.cpp)
- [F003 Flow](flow/F003.cpp)
- [F004 atcoder 名前空間の実装](flow/F004.cpp)（[AtCoder Library](https://github.com/atcoder/ac-library)）
- [M001 MinCostFlow](flow/M001.cpp)
- [M002 MinCostFlow](flow/M002.cpp)

## geometry

- [L106 幾何](geometry/L106.cpp)
- [L107 幾何 / 凸法](geometry/L107.cpp)

## graph

- [L024 木 / low link](graph/L024.cpp)
- [L025 木 / 木上で探索する時](graph/L025.cpp)
- [L027 Graph / DFS / ラムダ式](graph/L027.cpp)
- [L028 Graph / DFS / 関数](graph/L028.cpp)
- [L029 Graph / BFS / 迷路型](graph/L029.cpp)
- [L031 Graph / BFS](graph/L031.cpp)
- [L032 Graph / 01BFS](graph/L032.cpp)
- [L033 Graph / daiku](graph/L033.cpp)
- [L034 Graph / SCC](graph/L034.cpp)
- [L035 Graph / Bell / code](graph/L035.cpp)
- [L036 Graph / Bell / negativech](graph/L036.cpp)
- [L037 Graph / washall](graph/L037.cpp)
- [L038 Graph / topsort](graph/L038.cpp)

## grid

- [L015 迷路テンプレ](grid/L015.cpp)
- [L086 迷路checker](grid/L086.cpp)

## helpers

- [L065 ch / ch](helpers/L065.cpp)
- [L066 ch / mod](helpers/L066.cpp)
- [L067 ch / modt](helpers/L067.cpp)
- [L068 ch / min](helpers/L068.cpp)
- [L069 ch / max](helpers/L069.cpp)
- [L084 整数と文字列 / 整数→文字列](helpers/L084.cpp)
- [L085 整数と文字列 / 文字列→整数](helpers/L085.cpp)
- [L092 削除系](helpers/L092.cpp)
- [L095 permutation](helpers/L095.cpp)
- [L097 上から2個のみを保持する](helpers/L097.cpp)
- [L100 小数点出力](helpers/L100.cpp)
- [L101 小手先系 / ラムダ式](helpers/L101.cpp)
- [L102 小手先系 / ラムダ式](helpers/L102.cpp)
- [L103 小手先系 / tuple](helpers/L103.cpp)
- [L104 小手先系 / bit](helpers/L104.cpp)
- [L105 小手先系 / bit](helpers/L105.cpp)

## input

- [L005 string / cin >> n;](input/L005.cpp)
- [L006 string / n = s.size();](input/L006.cpp)
- [L007 木](input/L007.cpp)
- [L008 木　親をもらう](input/L008.cpp)
- [L009 木 cost](input/L009.cpp)
- [L010 グラフ](input/L010.cpp)
- [L011 グラフ cost](input/L011.cpp)
- [L012 2次元 / string](input/L012.cpp)
- [L013 2次元 / vii](input/L013.cpp)

## math

- [L039 数学系 / 畳み込み + ntt](math/L039.cpp)
- [L040 数学系 / Floor sum](math/L040.cpp)
- [L041 数学系 / 因数系　not / 因数](math/L041.cpp)
- [L042 数学系 / 因数系　not / 素因数分解](math/L042.cpp)
- [L044 数学系 / 因数系　not / 約数列挙](math/L044.cpp)
- [L045 数学系 / Matrix](math/L045.cpp)
- [L046 数学系 / ユークリッド](math/L046.cpp)
- [L070 高速なべき乗 / pow](math/L070.cpp)
- [L071 高速なべき乗 / powmod](math/L071.cpp)
- [L072 高速なべき乗 / pow mod 選択](math/L072.cpp)
- [L090 掃き出し法 / old](math/L090.cpp)
- [L091 掃き出し法](math/L091.cpp)

## search

- [L073 二分探索 / ラムダ](search/L073.cpp)
- [L074 二分探索 / 関数](search/L074.cpp)
- [L075 二分探索 / set](search/L075.cpp)
- [L076 二分探索 / 三分探索](search/L076.cpp)

## sequence

- [L082 尺取り法](sequence/L082.cpp)
- [L083 尺取り法](sequence/L083.cpp)
- [L087 LIS](sequence/L087.cpp)
- [L088 Mo](sequence/L088.cpp)
- [L093 マージ　カウント](sequence/L093.cpp)
- [L094 マージ](sequence/L094.cpp)

## string

- [L047 文字列系 / z-algorithm](string/L047.cpp)
- [L050 文字列系 / Aho-Corasick](string/L050.cpp)
- [L098 runlength](string/L098.cpp)
- [L099 runlength](string/L099.cpp)

## template

- [L003 テンプレート](template/L003.cpp)
- [L004 デフォルト](template/L004.cpp)
- [L056 template / 1](template/L056.cpp)
- [L057 template / 2](template/L057.cpp)
- [L058 template / 3](template/L058.cpp)
- [L059 template / 4.18](template/L059.cpp)
- [L060 template / 4.182](template/L060.cpp)
- [L061 template / 24.5.4](template/L061.cpp)
- [L108 atcoder acl](template/L108.cpp)

## tree

- [L016 木 / 木　LCA / cost木　LCA](tree/L016.cpp)
- [L017 木 / 木　LCA](tree/L017.cpp)
- [L018 木 / 木上のセグ木](tree/L018.cpp)
- [L019 木 / オイラーツアー](tree/L019.cpp)
- [L020 木 / 木　直径重心](tree/L020.cpp)
- [L021 木 / 重心分解](tree/L021.cpp)
- [L022 木 / HL 分解](tree/L022.cpp)
- [L023 木 / Auxiliary Tree](tree/L023.cpp)（未 AC）
- [L089 オイラーツアー](tree/L089.cpp)
