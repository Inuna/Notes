struct SCC {
    int n, dft, cnt;
    vector<vector<int>> e;
    vector<int> dfn, low, bel;
    vector<int> stk;
    SCC() {}
    SCC(int _n) {
        init(_n);
    }
    void init(int _n) {
        n = _n; dft = cnt = 0;
        e.resize(n + 1);
        dfn.resize(n + 1);
        low.resize(n + 1);
        bel.resize(n + 1);
    }
    void add(int u, int v) {
        e[u].emplace_back(v);
    }
    void dfs(int u) {
        dfn[u] = low[u] = ++dft;
        stk.emplace_back(u);
        for (auto v: e[u]) {
            if (!dfn[v]) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (!bel[v]) {
                low[u] = min(low[u], low[v]);
            }
        }
        if (low[u] == dfn[u]) {
            cnt++;
            while (true) {
                int v = stk.back();
                stk.pop_back();
                bel[v] = cnt;
                if (u == v) break;
            }
        }
    }
    void work() {
        for (int i = 1; i <= n; i++) if (!dfn[i]) dfs(i);
    }
};