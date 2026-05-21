using ull = unsigned long long;
const ull mod = (1ll << 61) - 1;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ull> dist(mod / 2, mod - 1);
const ull base = dist(rnd);
ull add(ull x, ull y) {
    x += y;
    if (x >= mod) x -= mod;
    return x;
}
ull mul(ull x, ull y) {
    __uint128_t z = __uint128_t(x) * y;
    return add(z >> 61, z & mod);
}
vector<ull> pw;
struct Hash {
    vector<ull> pre;
    Hash() {}
    Hash(string &s) {
        init(s);
    }
    void init(string &s) {
        int n = s.size();
        pre.resize(n + 1);
        if (pw.size() <= n) {
            if (pw.empty()) pw.emplace_back(1);
            int m = pw.size();
            pw.resize(n + 1);
            for (int i = m; i <= n; i++) {
                pw[i] = mul(pw[i - 1], base);
            }
        }
        for (int i = 1; i <= n; i++) {
            pre[i] = add(mul(pre[i - 1], base), s[i - 1]);
        }
    }
    ull get(int l, int r) {
        return add(pre[r], mod - mul(pre[l - 1], pw[r - l + 1]));
    }
};