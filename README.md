# library

[分野別スニペット一覧](snippets/README.md) · [数学](math.md)

## C++17 ライブラリ

| ヘッダ | 使用例 | 計算量 |
| --- | --- | --- |
| [Trie](string/trie.hpp) | `Trie<> t; t.insert("abc"); t.start_with("ab");` | 挿入・検索 O(文字列長) |
| [Rolling Hash](string/rolling_hash.hpp) | `RollingHash h("banana"); h.get_hash(1,4) == h.get_hash(3,6);` | 構築 O(n)、取得 O(1) |
| [Disjoint Sparse Table](data_structure/sparse_table.hpp) | `sparse_table<int> st({1,2,3}, 0); st.c(0,3); // 6` | 構築 O(n log n)、取得 O(1) |

区間はすべて半開区間 `[l,r)`。Trie の既定の文字種は英小文字です。Rolling Hash は衝突する可能性があります。Sparse Table は第2引数に単位元を指定し、既定では和を求めます。

## よく使うリンク

- tatyam さんの [テンプレート解説](https://trap.jp/post/1224/) ・ [記事で紹介された提出例](https://atcoder.jp/contests/arc113/submissions/20376392)
- suisen さんの [テンプレート](https://github.com/suisen-cp/cp-library-cpp/blob/main/library/template.cpp) ・ [ヘッダ](https://github.com/suisen-cp/cp-library-cpp/blob/main/library/template.hpp) ・ [構文解析](https://github.com/suisen-cp/cp-library-cpp/blob/main/library/icpc/parsing.hpp)
- [AtCoder Library 日本語ドキュメント](https://atcoder.github.io/ac-library/production/document_ja/)

## テスト

上の3ヘッダはリポジトリ直下で次のように確認できます。

```sh
g++ -std=c++17 -O2 tests/library.cpp -o test-library && ./test-library
```
