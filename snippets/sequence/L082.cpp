auto ch = [&]{
        if() return true;
        return false;
    };
    while(l < n){
        if(r == n || ch()){
            ans += r-l;
            st.erase(a[l]);
            ++l;
            //o(ans);
        }else{
            st.insert(a[r]);
            ++r;
        }
    }
