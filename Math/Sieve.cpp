void sieve() {
    vector<bool>is(N, 1);
    for(long long i = 2; i < N; i++) {
        if(is[i]) {
            primes.push_back(i);
            for(long long j = i * i; j < N; j += i)
                is[j] = 0;
        }
    }
}