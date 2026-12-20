# Rolling Hash

## 使い方

0-indexed の半開区間 `[l,r)` のハッシュを取る。別の文字列同士でも比較できる。

```cpp
RollingHash a("abracadabra"),b("abra");
bool ok = a.get_hash(0,4) == a.get_hash(7,11); // true
bool same = a.get_hash(7,11) == b.get_hash(0,4); // true
```

長さが同じ区間同士で比較する。2 種類の mod を使っても衝突の可能性はある。

[デフォルト](../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`pa`、`rep` を使用。

## コード

```cpp
struct RollingHash{
    ll mod[2] = {1000000007,1000000009};
    ll base[2] = {911382323,972663749};
    vi h[2],pw[2];

    RollingHash(const string &s = ""){
        init(s);
    }

    void init(const string &s){
        ll n = s.size();
        rep(j,2){
            h[j].assign(n+1,0);
            pw[j].assign(n+1,1);
            rep(i,n){
                ll c = (unsigned char)s[i]+1;
                h[j][i+1] = (h[j][i]*base[j]+c)%mod[j];
                pw[j][i+1] = pw[j][i]*base[j]%mod[j];
            }
        }
    }

    pa get_hash(ll l,ll r){
        assert(0 <= l && l <= r && r < (ll)h[0].size());
        auto get = [&](ll j){
            ll now = h[j][l]*pw[j][r-l]%mod[j];
            return (h[j][r]-now+mod[j])%mod[j];
        };
        return pa(get(0),get(1));
    }
};
```

## 計算量

構築・空間ともに O(n)、取得 O(1)。
`init(s)` で別の文字列に作り直せる。

[元のメモの参考提出（ABC141）](https://atcoder.jp/contests/abc141/submissions/15231520)
