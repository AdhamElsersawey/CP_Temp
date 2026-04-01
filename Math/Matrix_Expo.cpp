const int mod = 1e9 + 7;
ll add(ll a, ll b) { return (a % mod + b % mod + mod) % mod; }
ll mul(ll a, ll b) { return (a % mod * b % mod) % mod; }
struct Matrix {
    vector<vector<ll>>m;
    Matrix() {
        m.assign(2,vector<ll>(2,0));
    }
    Matrix operator*(Matrix&other)const{
        Matrix ans;
        rep(i,0,2)rep(j,0,2)rep(k,0,2){
            ans.m[i][j] = add(ans.m[i][j], mul(m[i][k],other.m[k][j]));
        }
        return ans;
    }
}base;
Matrix powmod(ll pw) {
    Matrix prod;
    prod.m[0][0] = 1; // base case (start position)
    while (pw) {
        if (pw & 1)prod = prod * base;
        base = base * base;
        pw /= 2;
    }
    return prod;
};
