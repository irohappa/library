# Persistent Segment Tree

abc453 g

```cpp
template <typename Monoid>
struct PersistentSegmentTree{
    using T = typename Monoid::T;
    struct Node{
        T dat;
        Node *l, *r;
    };
    using Np = Node*;

    private:
        ll n{};
        Monoid m;
        
        Np merge(Np l, Np r)const{
            return new Node{m.op(l->dat, r->dat),l,r};
        }

        Np build(ll l, ll r, const vector<T>& v)const{
            if(l + 1 == r) return new Node{v[l], nullptr, nullptr};
            Np lp = build(l, (l+r)/2, v);
            Np rp = build((l+r)/2, r, v);
            return merge(lp, rp);
        }

        Np set(ll a, const T& dat, Np it, ll l, ll r)const{
            if(a+1<=l || r<=a) return it;
            else if(a<=l && r<= a+1){
                return new Node{dat, nullptr, nullptr};
            }
            Np lp = set(a, dat, it->l, l, (l+r)/2);
            Np rp = set(a, dat, it->r, (l+r)/2, r);
            return merge(lp, rp);
        }

        Np update(ll a, const T& dat, Np it, ll l, ll r)const{
            if(a+1<=l || r<=a) return it;
            else if(a<=l && r<= a+1){
                return new Node{m.op(it->dat, dat), nullptr, nullptr};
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
        explicit PersistentSegmentTree(Monoid m_, ll n_):m(m_),n(n_){}

        Np build(const vector<T>& v)const{
            assert(n == (int)v.size());
            return build(0, n, v);
        }

        Np set(Np it, ll id, const T& dat)const{return set(id,dat,it,0,n);}

        T get(Np it, ll a)const{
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

        Np update(Np it, ll a, const T& dat)const{return update(a, dat, it, 0, n);}
        T prod(Np it, ll a, ll b)const{return prod(a, b, it, 0, n);}
        T all_prod(Np it)const{return it->dat;}
};      

struct monoid{
  using T = long long;
  static constexpr T op(const T& a, const T& b) {return a + b;}
  static constexpr T e() {return 0;}
};
//using Np = PersistentSegmentTree<monoid>::Np;

```
