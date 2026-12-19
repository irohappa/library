//idなし1周
using pdl = pair<ld,ld>;
using vpd = vector<pdl>;
vpd convex_hull(vpd ps){
    ll n = ps.size();
    sort(all(ps));
    ll dsi = 0;
    vpd qs;
    //down
    rep(i,n){
        while(dsi >= 2 && (qs[dsi-1].second-ps[i].second)*(qs[dsi-2].first-ps[i].first)>=(qs[dsi-2].second-ps[i].second)*(qs[dsi-1].first-ps[i].first)){
            qs.pop_back();
            --dsi;
        }
        qs.push_back(ps[i]);
        ++dsi;
    }
    ll si = dsi;
    rrep(i,n-1){
        while(si > dsi && (qs[si-1].second-ps[i].second)*(qs[si-2].first-ps[i].first)>=(qs[si-2].second-ps[i].second)*(qs[si-1].first-ps[i].first)){
            qs.pop_back();
            --si;
        }
        qs.push_back(ps[i]);
        ++si;
    }
    return qs;
};

long double dist(pdl a, pdl b) {
    return hypot<long double>(a.first - b.first, a.second - b.second);
}
