int n;
vi v1 , v2;
ll dp[20][2][2]; // dp[pos][num > a][num < b]
function<ll(int, int, int)> solve = [&](int i, bool f1, bool f2) -> ll {
    if (i == n) return 1;
    ll &ret = dp[i][f1][f2];
    if (~ret)return ret;
    ret = 0;
    int st = (f1 ? 0 : v1[i]), ed = (f2 ? 9 : v2[i]);
    for (int j = st; j <= ed; ++j) {
        ret += solve(i + 1, f1 | (j > v1[i]), f2 | (j < v2[i]));
    }
    return ret;
};