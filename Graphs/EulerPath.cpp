struct Euler {
    int n, m, tot;
    vector<vector<pair<int, int>>> adj;
    vector<int> deg, ans, vis, cur;
    Euler(){}
    Euler(int _n, int _m) {
        init(_n, _m);
    }
    void init(int _n, int _m) {
        n = _n, m = _m, tot = 1;
        adj.assign(n + 1, {});
        deg.assign(n + 1, 0);
    }
    void add(int u, int v) {
        adj[u].emplace_back(v, ++tot);
        adj[v].emplace_back(u, ++tot);
        deg[u]++, deg[v]++;
    }
    void dfs(int u) {
        while (cur[u] < adj[u].size()) {
            auto [v, id] = adj[u][cur[u]++];
            if (!vis[id]) {
                vis[id] = vis[id ^ 1] = true;
                dfs(v);
                ans.push_back(v);
            }
        }
    }
    bool work() {
        int s = 0, cnt = 0;
        for (int i = 1; i <= n; i++) {
            if (deg[i] % 2) {
                s = i;
                cnt++;
            }
        }
        if (cnt != 0 && cnt != 2) {
            return false;
        }
        if (s == 0) {
            for (int i = 1; i <= n; i++) {
                if (deg[i]) {
                    s = i;
                    break;
                }
            }
        }
        cur.assign(n + 1, 0);
        vis.assign(tot + 1, 0);
        ans.clear();
        dfs(s);
        ans.push_back(s);
        reverse(ans.begin(), ans.end());
        if (ans.size() != m + 1) {
            return false;
        }
        return true;
    }
};