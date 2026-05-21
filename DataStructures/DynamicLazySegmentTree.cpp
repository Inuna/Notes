using ll = long long;
struct Tag {
    Tag() : add(0) {}
    Tag(ll t) : add(t) {}
    ll add;
    void apply(const Tag &t) {
        add += t.add;
    }
};
struct Info {
    Info() : sum(0), sz(0) {}
    Info(ll t) : sum(t), sz(1) {}
    Info(int l, int r) : sum(0), sz(r - l + 1) {}
    ll sum, sz;
    void apply(const Tag &t) {
        sum += t.add * sz;
    }
};
Info operator+(const Info &a, const Info &b) {
    Info tmp;
    tmp.sum = a.sum + b.sum;
    tmp.sz = a.sz + b.sz;
    return tmp;
}
const int N = 1e5 + 5;
struct SegTree {
    int n, tot;
    int lc[N << 6], rc[N << 6];
    Info info[N << 6];
    Tag tag[N << 6];
    void init(int _n) {
        n = _n, tot = 0;
        newNode(1, n);
    }
    int newNode(int l, int r) {
        tot++;
        info[tot] = Info(l, r);
        tag[tot] = Tag();
        return tot;
    }
    void update(int p, int l, int r) {
        int mid = l + r >> 1;
        if (!lc[p]) lc[p] = newNode(l, mid);
        if (!rc[p]) rc[p] = newNode(mid + 1, r);
        info[p] = info[lc[p]] + info[rc[p]];
    }
    void apply(int p, const Tag &v) {
        info[p].apply(v);
        tag[p].apply(v);
    }
    void pushdown(int p, int l, int r) {
        int mid = (l + r) / 2;
        if (!lc[p]) lc[p] = newNode(l, mid);
        if (!rc[p]) rc[p] = newNode(mid + 1, r);
        apply(lc[p], tag[p]);
        apply(rc[p], tag[p]);
        tag[p] = Tag();
    }
    void modify(int p, int l, int r, int ql, int qr, const Tag &v) {
        if (l == ql && r == qr) {
            apply(p, v);
            return;
        }
        pushdown(p, l, r);
        int mid = (l + r) / 2;
        if (qr <= mid) {
            modify(lc[p], l, mid, ql, qr, v);
        } else if (ql > mid) {
            modify(rc[p], mid + 1, r, ql, qr, v);
        } else {
            modify(lc[p], l, mid, ql, mid, v);
            modify(rc[p], mid + 1, r, mid + 1, qr, v);
        }
        update(p, l, r);
    }
    void modify(int l, int r, const Tag &v) {
        modify(1, 1, n, l, r, v);
    }
    Info query(int p, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) {
            return info[p];
        }
        int mid = (l + r) / 2;
        pushdown(p, l, r);
        if (qr <= mid) return query(lc[p], l, mid, ql, qr);
        if (ql > mid) return query(rc[p], mid + 1, r, ql, qr);
        return query(lc[p], l, mid, ql, qr) + query(rc[p], mid + 1, r, ql, qr);
    }
    Info query(int l, int r) {
        return query(1, 1, n, l, r);
    }
}T;