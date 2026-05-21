struct UF {
    vector<int> p;
    UF() {}
    UF(int n) {
        init(n);
    }
    void init(int n) {
        p.resize(n + 1);
        iota(p.begin(), p.end(), 0);    
    }
    int find(int x) {
        if (x != p[x]) p[x] = find(p[x]);
        return p[x];
    }
    bool merge(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) {
            return false;
        }
        p[y] = x;
        return true;
    }
};