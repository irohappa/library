# Aho Corasick

## 使い方

空でないパターンをすべて `add(s)` で登録してから、`init()` を 1 回だけ呼ぶ。`add` は末尾の頂点番号を返す。

```cpp
Aho ac;
ac.add("a");
ac.add("aa");
ac.init();

ll v = 0,ans = 0;
for(char c:string("aaa")){
    v = ac(v,c);
    ans += ac[v]; // 順に 1, 2, 2 を足して合計 5
}
```

根は頂点 0。`ac(v,c)` は 1 文字読んだ後の頂点、`ac[v]` はその位置で終わるパターンの個数。重なる出現も、同じパターンの重複登録もすべて数える。別のテキストを読むときは `v = 0` に戻す。

[デフォルト](../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi` を使用。C++17 以上で、文字は `char` 単位。

## コード

```cpp

// Aho-Corasick
// https://youtu.be/BYoRvdgI5EU?t=9633
struct Aho{
    using MP = unordered_map<char,ll>;
    vector<MP> to;
    vi cnt,fail;
    Aho():to(1),cnt(1){}

    ll add(const string &s){
        assert(fail.empty() && !s.empty());
        ll v = 0;
        for(char c:s){
            if(!to[v].count(c)){
                to[v][c] = to.size();
                to.emplace_back();
                cnt.push_back(0);
            }
            v = to[v][c];
        }
        ++cnt[v];
        return v;
    }

    void init(){
        assert(fail.empty());
        fail.assign(to.size(),-1);
        queue<ll> q;
        q.push(0);
        while(!q.empty()){
            ll v = q.front();
            q.pop();
            for(auto [c,u]:to[v]){
                fail[u] = (*this)(fail[v],c);
                cnt[u] += cnt[fail[u]];
                q.push(u);
            }
        }
    }

    ll operator()(ll v,char c)const{
        while(v != -1){
            auto it = to[v].find(c);
            if(it != to[v].end()) return it->second;
            v = fail[v];
        }
        return 0;
    }

    ll operator[](ll v)const{ return cnt[v]; }
};
```

## 計算量

パターンの長さの総和を M、最長の長さを L、頂点数を V、テキスト長を N とする。`unordered_map` の操作を平均 O(1) とすると、登録と構築は合わせて O(M+1)、空間は O(V)。

1 文字の遷移で最大 L 回ほど失敗リンクをたどるが、根からの走査全体では O(N)。1 文字で深さは高々 1 増え、失敗リンクをたどるたびに減る。構築時も各パターンの経路に沿って失敗リンク先の深さを考えると同様。
