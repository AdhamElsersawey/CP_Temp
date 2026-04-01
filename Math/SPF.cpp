const int MAXN = 1e6;
vector <int> prime;
bool is_composite[MAXN];
int spf[MAXN];

void sieve (int n) {
    std::fill (is_composite, is_composite + n, false);
    for (int i = 2; i < n; ++i) {
        if (!is_composite[i]) {
            prime.push_back (i);
            spf[i] = i;
        }
        for (int j = 0; j < prime.size () && i * prime[j] < n; ++j) {
            is_composite[i * prime[j]] = true;
            spf[i * prime[j]] = prime[j];
            if (i % prime[j] == 0) break;
        }
    }
}