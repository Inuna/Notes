const int M = 2;
const int N = 5e5 + 5;
struct Trie {
    int val[N], tot;
    array<int, M> go[N];
    void init() {
        tot = 0;
        newNode();
    }
    int newNode() {
        tot++;
        go[tot].fill(0);
        val[tot] = 0;
        return tot;
    }
    void insert(string &s) {
        int u = 1;
        for (auto c: s) {
            int &v = go[u][c - 'a'];
            if (!v) {
                v = newNode();
            }
            u = v;
        }
        val[u] = 1;
    }
}T;