# Sliding Window

```cpp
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
```

```cpp
uto shakutori = [&](){
		ll l = 0, r = 0,ans = 0,now = 0;
    	while(l<n){
    		if(r==n || now == -1){
        		bool hantei = false;
          		if(now == -1) hantei = true;
           		++l;
           		if(hantei && now == 1) ans += r-l;
       		} else{
           		++r;
           		if(now == 1) ans += r-l;
       		}
       		//cout<<l<<r<<ans<<endl;
   		}
		return ans;
	};
```
