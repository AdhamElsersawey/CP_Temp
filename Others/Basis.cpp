template<typename T>
struct Basis {
    static const int SZ = 32;
    array<T, SZ> basis{};
    Basis() {}
    int Rank() {
        int rank = 0;
        for (auto x : basis)
            rank += (x > 0);
        return rank;
    }
    void Add(T x) {
        for (auto &y : basis) {
            if (y) x = min(x, x ^ y);
            else { y = x; x = 0; }
            if (!x) break;
        }
    }
};
Basis<int> b;