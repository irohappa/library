struct RangeAddSum{
    struct Node{
        long long val;
        long long l;
        long long r;
        bool operator==(const Node& other) const {
            return l == other.l && r == other.r && val == other.val;
        }
        bool operator!=(const Node& other) const {
            return !(*this == other);
        }
    };
    using T = Node;
    struct E{
        ll l;
        ll r;
        bool operator==(const E& other) const {
            return l == other.l && r == other.r;
        }
        bool operator!=(const E& other) const {
            return !(*this == other);
        }
    };

    static constexpr T op(const T& a, const T& b){
        if(a.l == a.r) return b;
        if(b.l == b.r) return a;
        T c = a;
        c.val += b.val;
        return c;
    }
    static constexpr T e(){ return {0, -1,-1}; }

    // fを作用するで
    static constexpr T mapping(const E& f, const T& x){
        T a = x;
        if(f.l != id().l) a.l = f.l;
        if(f.r != id().r) a.r = f.r;
        return a;
    }
    // g あるところに f を作用する
    static constexpr E composition(const E& f, const E& g){
        E h = g;
        if(f.l != -1) h.l = f.l;
        if(f.r != -1) h.r = f.r;
        return h;
    }
    static constexpr E id(){ return {-1,-1}; }
};

// 使い方:
// vector<RangeAddSum::Node> init(N, {0, 1}); // 初期値0, 長さ1で初期化
// lazy_segment_tree<RangeAddSum> seg(init);
// seg.apply(l, r, x); // [l, r) に x を足す
// seg.q(l, r).val;    // [l, r) の総和を求める
