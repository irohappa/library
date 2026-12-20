# Trie

## 使い方

英小文字の文字列を登録する。根は頂点 0。同じ文字列を複数回入れるとその回数分数える。

```cpp
Trie<> t;
t.insert("abc");
t.insert("abd");
t.insert("abc");
t.search("ab");        // false（完全一致）
t.start_with("ab");    // true（前方一致）
t.count_prefix("ab");  // 3
t.count_prefix("abc"); // 2
t.count();             // 3（登録数）
```

数字の文字列なら `Trie<10,'0'>`。整数をビット列として入れるなら `Trie<2,0> b;` として `b.insert_val(x,29);` で 29 ビット目から 0 ビット目までを登録する。ビット番号は 0 始まりで、幅は揃える。

[デフォルト](../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`rrep` を使用。

## コード

```cpp
template<int K = 26,int base = 'a'>
struct Trie{
    struct node{
        int to[K] = {}; // 0 は辺なし
        ll cnt = 0;
        vi id;
    };
    vector<node> g{1};

    ll size(){ return g.size(); }
    ll count(){ return g[0].cnt; }

    void insert(const string &s,ll id){
        ll v = 0;
        ++g[v].cnt;
        for(unsigned char c:s){
            ll i = c-base;
            assert(0 <= i && i < K);
            if(!g[v].to[i]){
                g[v].to[i] = size();
                g.emplace_back();
            }
            v = g[v].to[i];
            ++g[v].cnt;
        }
        g[v].id.push_back(id);
    }

    void insert(const string &s){
        insert(s,count());
    }

    ll find(const string &s){
        ll v = 0;
        for(unsigned char c:s){
            ll i = c-base;
            if(i < 0 || i >= K) return -1;
            ll u = g[v].to[i];
            if(!u) return -1;
            v = u;
        }
        return v;
    }

    ll count_prefix(const string &s){
        ll v = find(s);
        if(v == -1) return 0;
        return g[v].cnt;
    }

    bool search(const string &s,bool prefix = false){
        ll v = find(s);
        if(v == -1) return false;
        if(prefix) return g[v].cnt > 0;
        return !g[v].id.empty();
    }

    bool start_with(const string &s){
        return count_prefix(s) > 0;
    }

    void insert_val(unsigned long long x,ll max_bit = 29){
        static_assert(K == 2 && base == 0);
        assert(0 <= max_bit && max_bit < 64);
        string s;
        rrep(i,max_bit+1) s += char((x>>i)&1);
        insert(s);
    }
};
```

## 計算量とメモ

文字種数を固定すると、長さ L の文字列の追加は償却 O(L+1)、検索は O(L+1)。頂点数を V、登録数を N とすると空間は O(KV+N)。

`insert(s,id)` で番号を指定できる。省略時は 0 始まりの挿入順。`find(s)` は経路がなければ -1、あれば頂点番号 v を返す。`g[v].id` が完全一致した番号の一覧。
