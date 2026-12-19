auto sol = [&](ll m){
        return true;
    };
    auto tansaku = [&](){
        ll ok = -1,ng = inf;
        while(abs(ok-ng) > 1){
            ll mid = (ok + ng)/2;
            // ll mid = l + (r-l)/2;
            if(sol(mid)) ok = mid;
            else ng = mid;
          }
        return ok;
    };
