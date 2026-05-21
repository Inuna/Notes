template<class T>
struct ST {
    int n;
    vector<vector<T>> f;
    function<T(T, T)> g;
    ST() {}
    ST(vector<int>& a, function<T(T, T)> fu) {
        init(a, fu);
    }
    void init(vector<int> &a, function<T(T, T)> fu) {
        g = fu;
        n = a.size() - 1;
        f.resize(n + 1, vector<T>(__lg(n) + 1));
        for (int i = 1; i <= n; i++) f[i][0] = a[i];
        for (int i = 1; i <= __lg(n); i++) {
            for (int j = 1; j + (1 << i) - 1 <= n; j++) {
                f[j][i] = g(f[j][i - 1], f[j + (1 << i - 1)][i - 1]);
            }
        }
    }
    T query(int l, int r) {
        int k = __lg(r - l + 1);
        return g(f[l][k], f[r - (1 << k) + 1][k]);
    }
};