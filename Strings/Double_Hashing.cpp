const int mod1 = 1e9 + 7, mod2 = 1e9 + 9 , p1 = 31 , p2 = 53;
// MOD = (1LL << 61) - 1; good for hash numbers the numbers saved in array
// so the number ai < n
// 1e8 - 11 is also prime 
ll pow1(ll a, ll k,ll mod) {
    ll pw = 1;
    while (k) {
        if (k & 1) pw = pw * a % mod;
        a = a * a % mod;
        k >>= 1;
    }
    return pw;
}

ll add(ll a, ll b,ll mod) { return (a % mod + b % mod + mod) % mod; }

ll mul(ll a, ll b,ll mod) { return (a % mod * b % mod) % mod; }

ll inv(ll a,ll mod) { return pow1(a, mod - 2, mod); }


vector<ll> pw1 , pw2 , inv1 , inv2;
vector<ll> pref1, pref2;
void pre(int n){
    pw1.resize(n);
    pw2.resize(n);
    inv1.resize(n);
    inv2.resize(n);
    pw1[0] = pw2[0] = inv1[0] = inv2[0] = 1;
    ll mulInv1 = inv(p1, mod1), mulInv2 = inv(p2, mod2);
    for (int i = 1; i < n; ++i) {
        pw1[i] = mul(pw1[i - 1], p1, mod1);
        pw2[i] = mul(pw2[i - 1], p2, mod2);
        inv1[i] = mul(mulInv1, inv1[i - 1], mod1);
        inv2[i] = mul(mulInv2, inv2[i - 1], mod2);
    }
}

void getHash(string &s){
    pref1.resize(s.size());
    pref2.resize(s.size());
    for (int i = 0; i < s.size(); ++i) {
        if (i){
            pref1[i] = pref1[i-1];
            pref2[i] = pref2[i-1];
        }
        pref1[i] = add(pref1[i], mul(s[i] - 'a' + 1, pw1[i], mod1), mod1);
        pref2[i] = add(pref2[i], mul(s[i] - 'a' + 1, pw2[i], mod2), mod2);
    }
}

pi get(int i , int j){
    ll ret1 = mul(add(pref1[j], -(i ? pref1[i - 1] : 0), mod1), inv1[i], mod1);
    ll ret2 = mul(add(pref2[j], -(i ? pref2[i - 1] : 0), mod2), inv2[i],mod2);
    return {ret1, ret2};
}

struct HASH{
    size_t operator()(const pi &x) const {

        return hash<ll>()(((ll) x.F) ^ (((ll) x.S) << 32));
    }
};
// unordered_map<pi,int,HASH> st;
