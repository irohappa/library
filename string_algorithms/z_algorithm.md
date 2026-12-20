# Z Algorithm

## 使い方

`z[i]` は列全体と位置 i から始まる接尾辞の最長共通接頭辞の長さ。添字は 0 始まりで、空列なら空の配列を返す。

```cpp
string s = "aaaa";
vi z = ::z_algorithm(s); // {4,3,2,1}

string p = "aba",t = "ababa";
vi a = ::z_algorithm(p+"#"+t),ans;
ll m = p.size(),n = t.size();
rep(i,n) if(a[m+1+i] == m) ans.push_back(i); // {0,2}
```

空でないパターン `p` を探すには、両方に含まれない文字で区切って連結する。テキスト `t` の位置 i は連結後の位置 `m+1+i` に対応し、重なる一致も拾える。

[デフォルト](../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`rep` を使用。ACL の同名関数と区別するため `::z_algorithm` と呼ぶ。`string` や `vi` など、`size()` と添字アクセスが使え、要素を `==` で比較できる列を渡す。

## コード

```cpp
template<class T>
vi z_algorithm(const T &s){
    ll n = s.size();
    if(!n) return {};
    vi z(n);
    ll l = 0,r = 0;
    rep(i,1,n){
        // [l,r) は先頭と一致する区間のうち右端が最も遠いもの
        if(i < r) z[i] = min(r-i,z[i-l]);
        while(i+z[i] < n && s[z[i]] == s[i+z[i]]) ++z[i];
        if(i+z[i] > r){
            l = i;
            r = i+z[i];
        }
    }
    z[0] = n;
    return z;
}
```

## 計算量

長さを N とし、添字アクセスと要素の比較が O(1) なら時間・空間ともに O(N)。

元のメモの注記は「未定」。
