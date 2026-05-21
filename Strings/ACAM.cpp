const int M = 26;
const int N = 201000;
struct ACAM {
    int go[N][M], fail[N], tot;
    vector<int> b;
    void init() {
        tot = 1;
        fill(go[0], go[0] + M, 1);
    }
    int newNode() {
        tot++;
        fill(go[tot], go[tot] + M, 0);
        fail[tot] = 0;
        return tot;
    }
    int insert(string &s) {
        int u = 1;
        for (auto c: s) {
            int &v = go[u][c - 'a'];
            if (!v) {
                v = newNode();
            }
            u = v;
        }
        return u;
    }
    void build() {
        queue<int> q;
        q.push(1);
        while (!q.empty()) {
            int u = q.front();
            b.emplace_back(u);
            q.pop();
            for (int i = 0; i < M; i++) {
                int &v = go[u][i];
                if (!v) {
                    v = go[fail[u]][i];
                } else {
                    fail[v] = go[fail[u]][i];
                    q.push(v);
                }
            }
        }
    }
}g;