const int M = 26;
const int N = 1001000;
struct PAM {
    int go[N][M], fail[N], len[N];
    int tot, last;
    string s;
    void init() {
        tot = last = fail[0] = 1;
        fill(go[0], go[0] + M, 0);
        fill(go[1], go[1] + M, 0);
        len[1] = -1;
        s = ' ';
    }
    int newNode() {
        tot++;
        fill(go[tot], go[tot] + M, 0);
        fail[tot] = len[tot]= 0;
        return tot;
    }
    int find(int u, int i) {
        while (s[i - len[u] - 1] != s[i]) {
            u = fail[u];
        }
        return u;
    }
    void insert(char c) {
        int i = s.size();
        s += c;
        int u = find(last, i), x = c - 'a';
        int &v = go[u][x];
        if (!v) {
            int t = go[find(fail[u], i)][x];
            v = newNode();
            fail[v] = t;
            len[v] = len[u] + 2;
        }
        last = v;
    }
}p;

/**
 * @brief Palindrome_Partition
 * @param diff: len[x] - len[fail[x]]
 * @param slink: first y, diff[y] != diff[x], last element of NEXT arithmetic sequence
 */
for (int j = p.last; j > 1; j = p.slink[j]) {
    int dlt = p.len[p.slink[j]] + p.diff[j];
    g[j] = f[i - dlt];
    if (p.fail[j] != p.slink[j]) {
        g[j] += g[p.fail[j]];
    }
    f[i] += g[j];
}