#include <bits/stdc++.h>
using namespace std;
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
    Info(): mn(0), sum(0) {}
    Info(ll t): mn(0), sum(t) {}
    ll mn, sum;
    void apply(const Tag &t) {
        mn += t.add;
    }
};
Info operator+(const Info &a, const Info &b) {
    Info tmp;
    if (a.mn < b.mn) {
        tmp = a;
    } else if (a.mn > b.mn) {
        tmp = b;
    } else {
        tmp.mn = a.mn;
        tmp.sum = a.sum + b.sum;
    }
    return tmp;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    // in this problem len of [l, r] is r - l
    // [x, x] is empty!
    
    int n; cin >> n;
    vector<array<int, 4>> query;
    vector<int> b;
    for (int i = 1; i <= n; i++) {
        int l, r, d, u; cin >> l >> d >> r >> u;
        query.push_back({d, 1, l, r});
        query.push_back({u, -1, l, r});
        b.emplace_back(l);
        b.emplace_back(r);
    }
    sort(query.begin(), query.end());
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());

    int m = b.size() - 1;
    SegTree<Info, Tag> seg(m);
    for (int i = 1; i <= m; i++) {
        seg.a[i] = b[i] - b[i - 1];
    }
    seg.build(1, 1, m);
    int tot = seg.query(1, m).sum;
    int pre = 0;
    ll ans = 0;
    for (auto [now, val, l, r]: query) {
        int len = tot;
        auto res = seg.query(1, m);
        if (res.mn == 0) {
            len -= res.sum;
        }
        ans += 1ll * len * (now - pre);
        l = lower_bound(b.begin(), b.end(), l) - b.begin() + 1;
        r = lower_bound(b.begin(), b.end(), r) - b.begin();
        seg.modify(l, r, val);
        pre = now;
    }
    cout << ans << '\n';
    return 0;
}