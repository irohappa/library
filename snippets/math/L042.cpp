map<ll,ll> innsuubunnkai(ll x){
    map<ll,ll> num;
    for(ll i = 2;i*i<=x;++i){
        while(x%i == 0){
            x /= i;
            num[i]++;
        }
    }
    if(x != 1) num[x]++;
    return num;
}
