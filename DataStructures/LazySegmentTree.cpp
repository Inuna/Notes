using ll = long long;
template<class Info, class Tag>
struct SegTree {
    int n;
    vector<ll> a;
    vector<Info> info;
    vector<Tag> tag;
    SegTree() {}
    SegTree(int _n) {
        init(_n);
    }
    void init(int _n) {
        n = _n;
        a.assign(n + 1, 0);
        info.assign(n + 1 << 2, Info());
        tag.assign(n + 1 << 2, Tag());
    }
    void build(int p, int l, int r) {
        if (l == r) {
            info[p] = a[l];
            return ;
        }
        int mid = (l + r) >> 1;
        build(p << 1, l, mid);
        build(p << 1 | 1, mid + 1, r);
        update(p);
    }
    void update(int p) {
        info[p] = info[p << 1] + info[p << 1 | 1];
    }
    void apply(int p, const Tag &v) {
        info[p].apply(v);
        tag[p].apply(v);
    }
    void pushdown(int p) {
        apply(p << 1, tag[p]);
        apply(p << 1 | 1, tag[p]);
        tag[p] = Tag();
    }
    void change(int p, int l, int r, int x, const Info &v) {
        if (l == r) {
            info[p] = v;
            return;
        }
        int mid = (l + r) >> 1;
        pushdown(p);
        if (x <= mid) change(p << 1, l, mid, x, v);
        else change(p << 1 | 1, mid + 1, r, x, v);
        update(p);
    }
    void change(int p, const Info &v) {
        change(1, 1, n, p, v);
    }
    Info query(int p, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) return info[p];
        int mid = (l + r) >> 1;
        pushdown(p);
        if(qr <= mid) return query(p << 1, l, mid, ql, qr);
        if(ql > mid) return query(p << 1 | 1, mid + 1, r, ql, qr);
        return query(p << 1, l, mid, ql, qr) + query(p << 1 | 1, mid + 1, r, ql, qr);
    }
    Info query(int l, int r) {
        return query(1, 1, n, l, r);
    }
    void modify(int p, int l, int r, int ql, int qr, const Tag &v) {
        if (l == ql && r == qr) {
            apply(p, v);
            return;
        }
        int mid = (l + r) >> 1;
        pushdown(p);
        if (qr <= mid) {
            modify(p << 1, l, mid, ql, qr, v);
        } else if (ql > mid) {
            modify(p << 1 | 1, mid + 1, r, ql, qr, v);
        } else {
            modify(p << 1, l, mid, ql, mid, v);
            modify(p << 1 | 1, mid + 1, r, mid + 1, qr, v);
        }
        update(p);
    }
    void modify(int l, int r, const Tag &v) {
        return modify(1, 1, n, l, r, v);
    }
};
struct Tag {
    Tag(): add(0) {}
    Tag(ll t): add(t) {}
    ll add;
    void apply(const Tag &t) {
        add += t.add;
    }
};
struct Info {
    Info(): sum(0), sz(1) {}
    Info(ll t): sum(t), sz(1) {}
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