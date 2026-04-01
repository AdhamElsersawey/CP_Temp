template <class S, S (*op)(S, S), S (*e)()> struct segtree {

    public:
        segtree() : segtree(0) {}
        explicit segtree(int n) : segtree(std::vector<S>(n, e())) {}
        explicit segtree(const std::vector<S>& v) : _n(int(v.size())) {
            size = 1;
            log = 0;
            while (size < _n){
                size <<= 1;
                log++;
            }
            d = std::vector<S>(2 * size, e());
            for (int i = 0; i < _n; i++) d[size + i] = v[i];
            for (int i = size - 1; i >= 1; i--) {
                update(i);
            }
        }

        void set(int p, S x) {
            assert(0 <= p && p < _n);
            p += size;
            d[p] = x;
            for (int i = 1; i <= log; i++) update(p >> i);
        }

        S get(int p) const {
            assert(0 <= p && p < _n);
            return d[p + size];
        }

        S prod(int l, int r) const {
            assert(0 <= l && l <= r && r <= _n);
            S sml = e(), smr = e();
            l += size;
            r += size;

            while (l < r) {
                if (l & 1) sml = op(sml, d[l++]);
                if (r & 1) smr = op(d[--r], smr);
                l >>= 1;
                r >>= 1;
            }
            return op(sml, smr);
        }
        S find(int k){ // find the k-th from left
            int x = 1;
            while (x < size){
                int l = 2 * x, r = 2 * x + 1;
                if (d[l] < k){
                    k -= d[l];
                    x = r;
                }else{
                    x = l;
                }
            }
            return x - size ;
        }
        S all_prod() const { return d[1]; }
    private:
        int _n, size, log;
        std::vector<S> d;

        void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
};

struct node{
    int g , mn , cnt;
};
node op(node a ,node b){
    int x = 0;
    if (a.mn == b.mn){
        x = a.cnt + b.cnt;
    }else if(a.mn < b.mn){
        x = a.cnt;
    }else{
        x = b.cnt;
    }
    return {
            gcd(a.g,b.g),
            min(a.mn,b.mn),
            x
            };
}
node e(){
    return {0,OO,0};
}

node single(int x) {
    return {x, x, 1};
}