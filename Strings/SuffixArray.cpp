vector<int> sa, rk, ht;
struct SA {
    int n, M;
    string s;
    vector<int> c, x, y;
    SA (string s) {
        n = s.size(), M = 128;
        rk.assign(n + 1, 0), sa.assign(n + 1, 0), ht.assign(n + 1, 0);
        c.resize(max(M, n) + 1), x.resize(max(M, n) + 1), y.resize(max(M, n) + 1);
        for (int i = 1; i <= n; i++) ++c[x[i] = s[i - 1]];
        for (int i = 2; i <= M; i++) c[i] += c[i - 1]; 
        for (int i = n; i >= 1; i--) sa[c[x[i]]--] = i; 
        for (int k = 1; k <= n; k *= 2) {
            int p = 0;
            for (int i = n - k + 1; i <= n; i++) y[++p] = i;
            for (int i = 1; i <= n; i++) if (sa[i] > k) y[++p] = sa[i] - k;
            for (int i = 1; i <= M; i++) c[i] = 0;
            for (int i = 1; i <= n; i++) ++c[x[i]];
            for (int i = 2; i <= M; i++) c[i] += c[i - 1];
            for (int i = n; i >= 1; i--) sa[c[x[y[i]]]--] = y[i], y[i] = 0;
            swap(x, y);
            x[sa[1]] = p = 1;
            for (int i = 2; i <= n; i++) x[sa[i]] = (y[sa[i]] == y[sa[i - 1]] && y[sa[i] + k] == y[sa[i - 1] + k]) ? p : ++p;
            if (p == n) break;
            M = p;
        }
        int k = 0;
        for (int i = 1; i <= n; i++) rk[sa[i]] = i;
        for (int i = 1; i <= n; i++) if (rk[i] != 1) {
            if (k) --k;
            int j = sa[rk[i] - 1];
            while (j + k <= n && i + k <= n && s[i + k - 1] == s[j + k - 1]) ++k;
            ht[rk[i]] = k;
        }
    }
};