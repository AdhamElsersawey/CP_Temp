int n, dp[N][3] , color[N][3] , cur = 0;
vector<int> v;

int rec(int i, int state) {
    if (i == n)
        return state == 0 ? 0 : 1;

    if (color[i][state] == cur)
        return dp[i][state];

    color[i][state] = cur;
    int ans = 0;
    if (state == 0) { // 0
        ans = rec(i + 1, state);
        ans = max(ans, rec(i + 1, 1));
    } else if (state == 1) { // 1
        ans = rec(i + 1, state) * v[i];
        ans = max(ans, rec(i + 1, 2) * v[i]);
    } else { // 3
        ans = rec(i + 1, state);
    }
    return dp[i][state] = ans;
}