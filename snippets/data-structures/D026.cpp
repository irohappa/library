template<typename T>
struct goodset{
    set<T> st;
    void add(ll x){
        st.insert(x);
    }
    bool erase(ll x){
        bool f = (st.find(x) != st.end());
        if(f) st.erase(x);
        return f;
    }
    bool isin(ll x){
        bool f = (st.find(x) != st.end());
        return f;
    }
    ll upper_bound(ll x){
        auto it = st.upper_bound(x);
        if(it == st.end()) return -1;
        return (*it);
    }
    ll lower_bound(ll x){
        auto it = st.lower_bound(x);
        if(it == st.end()) return -1;
        return (*it);
    }
    ll rupper_bound(ll x){
        auto it = st.lower_bound(x);
        if(it == st.begin()) return -1;
        return (*it);
    }
    ll rlower_bound(ll x){
        auto it = st.upper_bound(x);
        if(it == st.begin()) return -1;
        --it;
        return (*it);
    }
};
