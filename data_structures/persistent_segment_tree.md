# Persistent Segment Tree

## 使い方

`<vector>`、`<deque>`、`<cassert>`、`using namespace std;`、`using ll = long long;` が必要。添字は 0 始まり、区間は半開区間 `[l,r)`。

```cpp
PersistentSegmentTree<monoid> seg(monoid{},3);
auto v0 = seg.build({1,2,3});
auto v1 = seg.set(v0,1,7);    // [1,7,3]
auto v2 = seg.update(v0,1,4); // [1,6,3]
assert(seg.get(v0,1) == 2);
assert(seg.prod(v1,1,3) == 10);
assert(seg.all_prod(v2) == 10);
```

`build` に長さ `n` の配列を渡し、各版の根 `Np` を保存する。`set` は代入、`update` は `op(元の値,引数)`。どちらも指定した版を残して新しい根を返す。根は同じ `seg` が生きている間だけ使う。ノードは `seg` がまとめて保持する。

`Monoid` に型 `T`、結合的な演算 `op`、単位元 `e()` を定義する。`prod` は左から順に畳み込み、空区間なら `e()` を返す。下の例は区間和で、途中の和も `ll` に収まることを仮定する。

## 計算量

演算と値のコピーを定数時間とする。構築は時間・空間ともに O(n)。1 回の更新は時間・追加ノード数ともに O(log n)。`get`、`prod` は O(log n)、`all_prod` は O(1) で、問い合わせではノードを作らない。

## 使用した問題

abc453 g

## コード

```cpp
template <typename Monoid>
struct PersistentSegmentTree{
    using T = typename Monoid::T;
    struct Node{
        T dat;
        const Node *l, *r;
    };
    using Np = const Node*;

    private:
        ll n{};
        Monoid m;
        mutable deque<Node> pool;

        Np make(const T& x,Np l = nullptr,Np r = nullptr)const{
            pool.push_back({x,l,r});
            return &pool.back();
        }

        Np merge(Np l, Np r)const{
            return make(m.op(l->dat,r->dat),l,r);
        }

        Np build(ll l, ll r, const vector<T>& v)const{
            if(l + 1 == r) return make(v[l]);
            Np lp = build(l, (l+r)/2, v);
            Np rp = build((l+r)/2, r, v);
            return merge(lp, rp);
        }

        Np set(ll a, const T& dat, Np it, ll l, ll r)const{
            if(a+1<=l || r<=a) return it;
            else if(a<=l && r<= a+1){
                return make(dat);
            }
            Np lp = set(a, dat, it->l, l, (l+r)/2);
            Np rp = set(a, dat, it->r, (l+r)/2, r);
            return merge(lp, rp);
        }

        Np update(ll a, const T& dat, Np it, ll l, ll r)const{
            if(a+1<=l || r<=a) return it;
            else if(a<=l && r<= a+1){
                return make(m.op(it->dat,dat));
            }
            Np lp = update(a, dat, it->l, l, (l+r)/2);
            Np rp = update(a, dat, it->r, (l+r)/2, r);
            return merge(lp, rp);
        }

        T prod(ll a, ll b, Np it, ll l, ll r)const{
            if(b<=l || r<=a) return m.e();
            if(a<=l && r<=b) return it->dat;

            T lp = prod(a, b, it->l, l, (l+r)/2);
            T rp = prod(a, b, it->r, (l+r)/2, r);
            return m.op(lp, rp);
        }

    public:
        PersistentSegmentTree() = default;
        explicit PersistentSegmentTree(Monoid m_, ll n_):n(n_),m(m_){}

        Np build(const vector<T>& v)const{
            assert(n == (ll)v.size());
            if(!n) return nullptr;
            return build(0, n, v);
        }

        Np set(Np it, ll id, const T& dat)const{
            assert(0 <= id && id < n);
            return set(id,dat,it,0,n);
        }

        T get(Np it, ll a)const{
            assert(0 <= a && a < n);
            ll l = 0, r = n;
            while(l+1 < r){
                ll mid = (l+r)/2;
                if(a<mid){
                    it = it->l;
                    r = mid;
                }else{
                    it = it->r;
                    l = mid;
                }
            }
            return it->dat;
        }

        Np update(Np it, ll a, const T& dat)const{
            assert(0 <= a && a < n);
            return update(a,dat,it,0,n);
        }
        T prod(Np it, ll a, ll b)const{
            assert(0 <= a && a <= b && b <= n);
            return prod(a,b,it,0,n);
        }
        T all_prod(Np it)const{return n ? it->dat : m.e();}
};

struct monoid{
  using T = long long;
  static constexpr T op(const T& a, const T& b) {return a + b;}
  static constexpr T e() {return 0;}
};
//using Np = PersistentSegmentTree<monoid>::Np;

```
