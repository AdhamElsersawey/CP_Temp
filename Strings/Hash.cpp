mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
template <typename T>
T rand(T l, T r) {
    return uniform_int_distribution<T>(l, r)(rng);
}
// int x = rand<ll>(1,1e9);
const int MOD = (1LL << 61) - 1;
const int N = 1e6 + 7;
ll pow1(ll a, ll k) {
    ll pw = 1;
    while (k) {
        if (k & 1) pw = pw * a % MOD;
        a = a * a % MOD;
        k >>= 1;
    }
    return pw;
}
 
ll add(ll a, ll b) { return (a % MOD + b % MOD + MOD) % MOD; }
 
ll mul(ll a, ll b) { return (a % MOD * b % MOD) % MOD; }
 
ll inv(ll a) { return pow1(a, MOD - 2); }
int h[N];
void pre(){
    for (int i = 0; i < N; ++i) {
        h[i] = rand < ll > (1, MOD - 1);
    }
}