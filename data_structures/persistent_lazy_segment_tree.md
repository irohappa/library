# Persistent Lazy Segment Tree

## 使い方

`<vector>`、`<deque>`、`<cassert>`、`using namespace std;`、`using ll = long long;` が必要。添字は 0 始まり、区間は半開区間 `[l,r)`。

```cpp
PersistentLazySegmentTree<affine_monoid> seg(affine_monoid{},3);
auto v0 = seg.build({1,2,3});
auto v1 = seg.apply(v0,0,3,{2,1}); // [3,5,7]
auto v2 = seg.apply(v0,1,3,{0,4}); // [1,4,4]
auto v3 = seg.copy_range(v1,v2,1,2); // [3,4,7]
assert(seg.get(v0,1) == 2);
assert(seg.prod(v1,0,2) == 8);
assert(seg.all_prod(v3) == 14);
```

`build` に長さ `n` の配列を渡す。各版の根 `Np` を保存すれば、どの版からでも分岐できる。`apply` は区間に作用を適用し、`copy_range(dst,src,l,r)` は `dst` の区間を `src` の同じ区間で置き換える。どちらも元の版を保って新しい根を返す。空区間では元の根を返し、`prod` は単位元を返す。根は同じ `seg` が生きている間だけ使う。

下の例は `998244353` を法とする区間和。`{a,b}` は各要素を `a*x+b` に変える。初期値と係数は 0 以上、法未満にそろえる。

差し替えるときは `T` の結合的な演算 `op` と単位元 `e()`、作用 `F` と恒等作用 `id()` を用意する。`mapping(f,x,len)` は長さ `len` の区間の集約値を変換し、左右に作用させてから `op` した結果と一致させる。`composition(f,g)` は **g の後に f**。恒等作用の判定に `!=` を使う。

## 計算量

演算と値のコピーを定数時間とする。構築は時間・空間ともに O(n)。`apply`、`copy_range` は時間・追加ノード数ともに O(log n)。`prod`、`get` は O(log n)、`all_prod` は O(1)。問い合わせではノードを作らない。

## 参考

<https://judge.yosupo.jp/submission/366718>

## コード

```cpp
template <typename Monoid>
struct PersistentLazySegmentTree{
    using T = typename Monoid::T;
    using F = typename Monoid::F;
    struct Node{
        T dat;
        F laz; // dat には反映済み、子には未反映
        const Node *l,*r;
    };
    using Np = const Node*;

    private:
        ll n;
        Monoid m;
        mutable deque<Node> pool;

        Np make(const T& x,const F& f,Np l = nullptr,Np r = nullptr)const{
            pool.push_back({x,f,l,r});
            return &pool.back();
        }
        Np merge(Np l,Np r)const{
            return make(m.op(l->dat,r->dat),m.id(),l,r);
        }
        Np build(ll l,ll r,const vector<T>& v)const{
            if(l+1 == r) return make(v[l],m.id());
            ll mid = (l+r)/2;
            return merge(build(l,mid,v),build(mid,r,v));
        }
        Np reflect(Np it,F f,ll len)const{
            if(f != m.id()){
                return make(m.mapping(f,it->dat,len),m.composition(f,it->laz),it->l,it->r);
            }
            return it;
        }

        // 範囲外は dst、範囲内は src。祖先からの作用をそれぞれ持ち回る。
        Np copy_range(Np dst,Np src,ll a,ll b,ll l,ll r,F fd,F fs)const{
            if(b <= l || r <= a) return reflect(dst,fd,r-l);
            if(a <= l && r <= b) return reflect(src,fs,r-l);
            fd = m.composition(fd,dst->laz);
            fs = m.composition(fs,src->laz);
            ll mid = (l+r)/2;
            Np lp = copy_range(dst->l,src->l,a,b,l,mid,fd,fs);
            Np rp = copy_range(dst->r,src->r,a,b,mid,r,fd,fs);
            return merge(lp,rp);
        }
        T prod(Np it,ll a,ll b,ll l,ll r,F f)const{
            if(b <= l || r <= a) return m.e();
            if(a <= l && r <= b) return m.mapping(f,it->dat,r-l);
            f = m.composition(f,it->laz);
            ll mid = (l+r)/2;
            T lp = prod(it->l,a,b,l,mid,f);
            T rp = prod(it->r,a,b,mid,r,f);
            return m.op(lp,rp);
        }

    public:
        explicit PersistentLazySegmentTree(Monoid m_,ll n_):n(n_),m(m_){}
        Np build(const vector<T>& v)const{
            assert(n == (ll)v.size());
            return n ? build(0,n,v) : nullptr;
        }
        Np apply(Np it,ll l,ll r,const F& f)const{
            assert(0 <= l && l <= r && r <= n);
            if(l == r) return it;
            // 自分自身をコピーし、コピー元だけに f をかける
            return copy_range(it,it,l,r,0,n,m.id(),f);
        }
        Np copy_range(Np dst,Np src,ll l,ll r)const{
            assert(0 <= l && l <= r && r <= n);
            if(l == r) return dst;
            return copy_range(dst,src,l,r,0,n,m.id(),m.id());
        }
        T prod(Np it,ll l,ll r)const{
            assert(0 <= l && l <= r && r <= n);
            return prod(it,l,r,0,n,m.id());
        }
        T get(Np it,ll i)const{
            assert(0 <= i && i < n);
            return prod(it,i,i+1);
        }
        T all_prod(Np it)const{return n ? it->dat : m.e();}
};

struct affine_monoid{
    static constexpr ll mod = 998244353;
    using T = ll;
    struct F{
        ll a,b;
        bool operator!=(const F& f)const{return a != f.a || b != f.b;}
    };
    static T op(T x,T y){return (x+y)%mod;}
    static T e(){return 0;}
    static T mapping(F f,T x,ll len){
        return (f.a*x + f.b*(len%mod))%mod;
    }
    static F composition(F f,F g){
        return {f.a*g.a%mod,(f.a*g.b+f.b)%mod};
    }
    static F id(){return {1,0};}
};
```
