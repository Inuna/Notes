using ll = long long;
struct Fenwick {
    int n;
    vector<ll> c;
    Fenwick() {}
    Fenwick(int _n) {
        init(_n);
    }
    void init(int _n) {
        n = _n;
        c.assign(n + 1, 0);
    }
    void add(int x, ll s) {
        for (; x <= n; x += x & -x) {
            c[x] += s;
        }
    }
    ll sum(int x) {
        ll s = 0;
        for (; x; x -= x & -x) {
            s += c[x];
        }
        return s;
    }    
    int select(int k) { // max x where c[x] < k
        int x = 0, sum = 0;
        for (int i = 1 << __lg(n); i; i /= 2) {
            if (x + i <= n && sum + c[x + i] < k) {
                x += i;
                sum += c[x];
            }
        }
        return x;
    }
};