ld ng = 0.0,ok = inf;
    auto sol = [&](ld x){
        ld f = powl(2,x/1.5);
        ld ans = x + n/f;
        return ans;
    };
    rep(i,120){
        // ld l = (ng*2+ok)/3,r = (ng+ok*2)/3;
        ld d = (ok-ng),l = ng + d/3,r = ok - d/3;
        if(sol(l)<sol(r)) ok = r;
        else ng = l;
    }
