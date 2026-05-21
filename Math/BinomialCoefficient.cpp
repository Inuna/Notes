using ll = long long;
const int mod = 1e9 + 7;
ll power(ll a, ll k) {
    ll res = 1;
    for (; k; k >>= 1, a = a * a % mod) {
        if (k & 1) res = res * a % mod;
    }
    return res;
}
const int N = 2e5 + 5;
struct Comb {
    ll fac[N], invf[N];
    void init() {
        fac[0] = invf[0] = 1;
        for(int i = 1; i < N; i++){
            fac[i] = fac[i - 1] * i % mod;
        }
        invf[N - 1] = power(fac[N - 1], mod - 2);
        for (int i = N - 1; i > 0; i--) {
            invf[i - 1] = invf[i] * i % mod;
        }
    }
    ll binom(int n, int k) {
        if (n < k || k < 0) return 0;
        return fac[n] * invf[n - k] % mod * invf[k] % mod;
    }
}comb;
ll lucas(ll n, ll k) {
    if (k < 0 || k > n) return 0;
    ll res = 1;
    while (n > 0 || k > 0) {
        int ni = n % mod, ki = k % mod;
        if (ki > ni) return 0;
        res = res * comb.fac[ni] % mod * comb.invf[ki] % mod * comb.invf[ni - ki] % mod;
        n /= mod;
        k /= mod;
    }
    return res;
}