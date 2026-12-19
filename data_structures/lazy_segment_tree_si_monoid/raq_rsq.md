# RAQ RSQ

```cpp
struct RangeAddSum{
    struct Node{
        long long val;
        long long len;
    };
    using T = Node;
    struct ti{
    long long val;
    long long flip;
    bool operator==(const mo& other) const {
            return val == other.val && flip == other.flip;
        }
        bool operator!=(const mo& other) const {
            return !(*this == other);
        }
    };
    using E = long long;

    static constexpr T op(const T& a, const T& b){
        return {a.val + b.val, a.len + b.len};
    }
    static constexpr T e(){ return {0, 0}; }

    // fを加算すると、合計は (f * 区間の長さ) だけ増える
    static constexpr T mapping(const E& f, const T& x){
        return {x.val + f * x.len, x.len};
    }
    static constexpr E composition(const E& f, const E& g){
        return f + g;
    }
    static constexpr E id(){ return 0; }
};

// 使い方:
// vector<RangeAddSum::Node> init(N, {0, 1}); // 初期値0, 長さ1で初期化
// lazy_segment_tree<RangeAddSum> seg(init);
// seg.apply(l, r, x); // [l, r) に x を足す
// seg.q(l, r).val;    // [l, r) の総和を求める
```
