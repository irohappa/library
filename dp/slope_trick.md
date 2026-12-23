# Slope Trick（軽量版）

## 使い方

初期値は全域で `f(x) = 0`。凸な区分線形関数の最小値と、最小値をとる閉区間を管理する。
[デフォルト](../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`pq`（小さい順）、`inf` を使う。`solve` の前に貼る。

```cpp
slope_trick st;
st.add_abs(3);
st.shift(-1,1); // 直前の位置から左右に 1 まで動ける
st.add_abs(7);
assert(st.mn == 3);
assert(st.l() == 4 && st.r() == 7);
st.prefix_min();
assert(st.l() == 4 && st.r() == inf);
```

| 操作 | 更新後の関数 |
| --- | --- |
| `st.mn += c` | `f(x) + c` |
| `st.add_a_x(a)` | `f(x) + max(a-x,0)` |
| `st.add_x_a(a)` | `f(x) + max(x-a,0)` |
| `st.add_abs(a)` | $f(x)+\lvert x-a\rvert$ |
| `st.prefix_min()` | $\min_{y\le x} f(y)$ |
| `st.suffix_min()` | $\min_{y\ge x} f(y)$ |
| `st.shift(a,b)` | $\min_{x-b\le y\le x-a} f(y)$（$a\le b$） |
| `st.shift(a)` | `f(x-a)` |

`st.mn` が最小値。`[st.l(),st.r()]` の端が無限なら `-inf`、`inf` を返す。折れ点の座標は常に `(-inf,inf)` に収め、累積移動量や中間計算も `ll` に収まる範囲で使う。

## 計算量

操作回数を n として、折れ点の追加は償却 O(log(n+2))、それ以外は償却 O(1)。空間 O(n)。

## コード

```cpp
struct slope_trick{
    priority_queue<ll> L;
    pq<ll> R;
    ll mn = 0,dl = 0,dr = 0;

    ll l() const{ return L.empty() ? -inf : L.top()+dl; }
    ll r() const{ return R.empty() ? inf : R.top()+dr; }

    void add_a_x(ll a){
        mn += max(0LL,a-r());
        R.push(a-dr);
        L.push(r()-dl);
        R.pop();
    }
    void add_x_a(ll a){
        mn += max(0LL,l()-a);
        L.push(a-dl);
        R.push(l()-dr);
        L.pop();
    }
    void add_abs(ll a){
        add_a_x(a);
        add_x_a(a);
    }
    void prefix_min(){ R = {}; }
    void suffix_min(){ L = {}; }
    void shift(ll a,ll b){
        assert(a <= b);
        dl += a;
        dr += b;
    }
    void shift(ll a){ shift(a,a); }
};
```
