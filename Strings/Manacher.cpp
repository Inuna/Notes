vector<int> manacher(string &s) {
    int n = s.size();
    string t = " #";
    for (auto c: s) {
        t += c;
        t += '#';
    }
    int P = 0, R = 0;
    vector<int> f(t.size());
    for (int i = 1; i <= 2 * n + 1; i++) {
        if (i > R) {
            f[i] = 1;
        } else {
            f[i] = min(f[2 * P - i], R - i + 1);
        }
        while (i - f[i] > 0 && i + f[i] <= 2 * n + 1 && t[i - f[i]] == t[i + f[i]]) {
            f[i]++;
        }
        if (i + f[i] - 1 > R) {
            P = i, R = i + f[i] - 1;
        }
    }
    return f;
}