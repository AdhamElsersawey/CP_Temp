struct SEG {
    int pref, suf, mx, sum;

    SEG() {
        pref = suf = mx = sum = 0;
    }

    SEG(int a, int b, int c, int d) : pref(a), suf(b), mx(c), sum(d) {}
};

struct segtree {
    int size;
    vector<int> values;
    vector<int> operations;

    int NEUTRAL_ELEMENT = -1;
    int NO_OPERATION = 0;

    segtree(int n) {
        size = 1;
        while (size < n) size *= 2;
        operations.resize(2 * size, NO_OPERATION);
        values.resize(2 * size);
    }


    int combine_operation(int a, int b) {
        return a + b;
    }

    void apply_combine_operation(int &a, int b) {
        if (b == NO_OPERATION) return;
        a = combine_operation(a, b);
    }


    int modify_operation(int a, int b, int len) {
        return a + b;
    }

    void apply_modify_operation(int &a, int b, int len) {
        if (b == NO_OPERATION) return;
        a = modify_operation(a, b, len);
    }

    int merge(int a, int b) {
        return max(a, b);
    }


    void propagate(int x, int lx, int rx) {
        if (rx - lx == 1 || operations[x] == NO_OPERATION) return;

        int m = (lx + rx) / 2;
        apply_combine_operation(operations[2 * x + 1], operations[x]);
        apply_modify_operation(values[2 * x + 1], operations[x], m - lx);
        apply_combine_operation(operations[2 * x + 2], operations[x]);
        apply_modify_operation(values[2 * x + 2], operations[x], rx - m);

        operations[x] = NO_OPERATION;

    }


    void update(int l, int r, int v, int x, int lx, int rx) {
        propagate(x, lx, rx);
        if (lx >= r || l >= rx) return;
        if (lx >= l && rx <= r) {
            apply_combine_operation(operations[x], v);
            apply_modify_operation(values[x], v, rx - lx);
            return;
        }
        int m = (lx + rx) / 2;
        update(l, r, v, 2 * x + 1, lx, m);
        update(l, r, v, 2 * x + 2, m, rx);

        values[x] = merge(values[2 * x + 1], values[2 * x + 2]);
    }

    void update(int l, int r, int v) {
        update(l, r, v, 0, 0, size);
    }

    int query(int l, int r, int x, int lx, int rx) {
        propagate(x, lx, rx);
        if (lx >= r || l >= rx) return NEUTRAL_ELEMENT;
        if (lx >= l && rx <= r) {
            return values[x];
        }
        int m = (lx + rx) / 2;
        int s1 = query(l, r, 2 * x + 1, lx, m);
        int s2 = query(l, r, 2 * x + 2, m, rx);
        int ret = merge(s1, s2);
        return ret;
    }

    int query(int l, int r) {
        return query(l, r, 0, 0, size);
    }

    int find(int v, int l, int x, int lx, int rx) {
        propagate(x, lx, rx);
        if (values[x] < v)return NEUTRAL_ELEMENT;
        if (rx <= l) return NEUTRAL_ELEMENT;
        if (rx - lx == 1) {
            if (values[x] >= v) return lx;
            return NEUTRAL_ELEMENT;
        }
        int m = (lx + rx) / 2;
        int ret = find(v, l, 2 * x + 1, lx, m);
        if (ret == -1)return find(v, l, 2 * x + 2, m, rx);
        return ret;
    }

    int find(int v, int l) {
        return find(v, l, 0, 0, size);
    }

};