vector<int> KMP(string &s) {
    int n = (int)s.length();
    vector<int> pi(n), freq(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j])
            j = pi[j-1];
        if (s[i] == s[j])
            j++;
        pi[i] = j;
    }
    // count freq of all proper pref that match a suf
    for (auto x : pi)freq[x]++;
    for (int i = n - 1; i; --i) {
        freq[pi[i - 1]] += freq[i];
    }
    return pi;
}
void automaton(string s, vector<vector<int>>& aut) {
//    s += '#';
    int n = s.size();
    vi pi = KMP(s);
    aut.assign(n + 10, vector<int>(26));
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) {
            if (i > 0 && 'a' + c != s[i])
                aut[i][c] = aut[pi[i-1]][c];
            else
                aut[i][c] = i + ('a' + c == s[i]);
        }
    }
}