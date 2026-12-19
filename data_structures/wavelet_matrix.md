# Wavelet Matrix

```cpp

struct Wavelet_Matrix{
    //https://info.atcoder.jp/entry/algorithm_lectures/wavelet_matrix_basic
    ll H,N;
    vvi dat;
    Wavelet_Matrix(ll h,vi a):H(h),N(a.size()),dat(h){
        for(int h=H-1;h>=0;--h){
            dat[h].resize(N+1);
            vi l,r;
            for(int i=0;i<N;++i){
                ll x = ((a[i]>>h)&1);
                dat[h][i+1] = x;
                (x==1?r:l).emplace_back(a[i]);
            }
            ll ls = l.size(),rs = r.size();
            for(int i = 0;i<ls;++i) a[i] = l[i];
            for(int i = 0;i<rs;++i) a[i+ls] = r[i];
            //なんと prefix sum をとる
            for(int i = 0;i<N;++i) dat[h][i+1] += dat[h][i];
        }
    }
    
    tuple<ll,ll,ll,ll> get_subtree(ll h,ll l,ll r){
        //get subtree of(h+1,l,r)
        ll a1 = dat[h][l],a0 = l-a1;
        ll b1 = dat[h][r],b0 = r-b1;
        ll c0 = N - dat[h][N];
        return {a0,b0,c0+a1,c0+b1};
    }
    
    ll kth_smallest(ll L,ll R,ll k){
        assert(0<=L && L<R && R<=N && 0<=k && k<R-L);
        return kth_smallest_rec(H,L,R,k);
    }
    ll kth_smallest_rec(ll h,ll l,ll r,ll k){
        if(h == 0) return 0;
        auto [l0,r0,l1,r1] = get_subtree(h-1,l,r);
        ll left_size = r0-l0;
        if(k<left_size) return kth_smallest_rec(h-1,l0,r0,k);
        return (1<<(h-1)) + kth_smallest_rec(h-1,l1,r1,k-left_size);
    }
    ll cnt_lowwer(ll h,ll l,ll r,ll x){
        // cnt[l,r) において x 以上
        if(h == 0) return r-l;
        auto [l0,r0,l1,r1] = get_subtree(h-1,l,r);
        ll left_size = r0-l0,right_size = r1-l1;
        if(x>>(h-1)&1) return cnt_lowwer(h-1,l1,r1,x);
        return right_size + cnt_lowwer(h-1,l0,r0,x);
    }
};
```
