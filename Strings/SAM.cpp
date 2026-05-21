const int M = 26;
const int N = 401000; // 2*|S|
struct SAM {
    int len[N], link[N], tot;
    array<int, M> go[N];
    void init() {
        tot = 1;
        go[1].fill(0);
    }
    int newNode() {
        tot++;
        go[tot].fill(0);
        len[tot] = link[tot] = 0;
        return tot;
    }
    int extend(int p, char ch) {
        int c = ch - 'a';
        int cur = newNode();
        len[cur] = len[p] + 1;
        for (; p && !go[p][c]; p = link[p]) {
            go[p][c] = cur;
        }
        if (!p) {
            link[cur] = 1;
        } else {
            int q = go[p][c];
            if (len[q] == len[p] + 1) {
                link[cur] = q;
            } else {
                int nq = newNode();
                link[nq] = link[q];
                len[nq] = len[p] + 1;
                go[nq] = go[q];
                for (; p && go[p][c] == q; p = link[p]) {
                    go[p][c] = nq;
                }
                link[q] = link[cur] = nq;
            }
        }
        return cur;
    }
}g;

// radix sort
vector<int> a(n + 1), b(g.tot + 1);
for (int i = 1; i <= g.tot; i++) {
    a[g.len[i]]++;
}
for (int i = 1; i <= n; i++) {
    a[i] += a[i - 1];
}
for (int i = 1; i <= g.tot; i++) {
    b[a[g.len[i]]--] = i;
}
// binary lifting
vector<vector<int>> pr(g.tot + 1, vector<int>(20));
for (int i = 1; i <= g.tot; i++) {
    int u = b[i];
    pr[u][0] = g.link[u];
    for (int j = 1; j < 20; j++) {
        pr[u][j] = pr[pr[u][j - 1]][j - 1];
    }
}