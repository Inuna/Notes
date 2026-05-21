using ll = long long;
const int N = 2e5 + 5;
struct PSegTree {
    int ls[N << 5], rs[N << 5], tot;
    ll val[N << 5];
    int n;

    void init(int _n) {
        tot = 0;
        n = _n;
    }
    int newNode() {
        ++tot;
        ls[tot] = rs[tot] = val[tot] = 0;
        return tot;
    }
    void update(int p) {
        val[p] = val[ls[p]] + val[rs[p]];
    }
    int build(int l, int r) {
        int p = newNode();
        if (l == r) {
            return p;
        }
        int mid = (l + r) >> 1;
        ls[p] = build(l, mid);
        rs[p] = build(mid + 1, r);
        return p;
    }
    int clone(int p) {
        int q = newNode();
        ls[q] = ls[p]; rs[q] = rs[p]; val[q] = val[p];
        return q;
    }
    int change(int p, int l, int r, int x, int v) {
        p = clone(p);
        if (l == r) {
            val[p] = v;
            return p;
        }
        int mid = (l + r) >> 1;
        if (x <= mid) {
            ls[p] = change(ls[p], l, mid, x, v);
        } else {
            rs[p] = change(rs[p], mid + 1, r, x, v);
        }
        update(p);
        return p;
    }
    ll query(int p, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) {
            return val[p];
        }
        int mid = (l + r) >> 1, res = 0;
        if (qr <= mid) {
            return query(ls[p], l, mid, ql, qr);
        } else if (ql > mid) {
            return query(rs[p], mid + 1, r, ql, qr);
        } else {
            return query(ls[p], l, mid, ql, qr) + query(rs[p], mid + 1, r, ql, qr);
        }
    }
    int change(int ver, int x, int v) {
        return change(ver, 1, n, x, v);
    }
    ll query(int ver, int ql, int qr) {
        return query(ver, 1, n, ql, qr);
    }
}T;