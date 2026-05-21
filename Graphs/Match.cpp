struct Match {
    int n, m;
    vector<vector<int>> e;
    vector<int> vis, mat;
    Match() {}
    Match(int _n, int _m) {
        init(_n, _m);
    }
    void init(int _n, int _m) {
        n = _n, m = _m;
        e.assign(n + 1, {});
        mat.assign(m + 1, 0);
    }
    void add(int u, int v) {
        e[u].emplace_back(v);
    }
    bool dfs(int u) {
        for (auto v: e[u]) if (!vis[v]) {
            vis[v] = 1;
            if (!mat[v] || dfs(mat[v])) {
                mat[v] = u;
                return 1;
            }
        }
        return 0;
    }
    void work() {
        for (int i = 1; i <= n; i++) {
            vis.assign(m + 1, 0);
            dfs(i);
        }
    }
};