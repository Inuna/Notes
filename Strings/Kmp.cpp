vector<int> kmp(string s) {
    int n = s.size(), j = 0;
    vector<int> f(n + 1);
    for (int i = 2; i <= n; i++) {
        while (j && s[j] != s[i - 1]) {
            j = f[j];
        }
        if (s[j] == s[i - 1]) {
            j++;
        }
        f[i] = j;
    }
    return f;
}