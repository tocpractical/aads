#include <bits/stdc++.h>
using namespace std;
void computeLPS(string p, int lps[]) {
    int m = p.size();
    int len = 0;
    lps[0] = 0;
    int i = 1;
    while (i < m) {
        if (p[i] == p[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) len = lps[len - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
}
int main() {
    string text, pat;
    cout<<"enter text:";
    getline(cin, text);
    cout<<"enter pattern:";
    getline(cin, pat);
    int n = text.size();
    int m = pat.size();
    int lps[10000];
    computeLPS(pat, lps);
    int i = 0, j = 0;
    while (i < n) {
        if (text[i] == pat[j]) {
            i++;
            j++;
        }if (j == m) {
            cout << "Pattern at index " << i - j << endl;
            j = lps[j - 1];
        } else if (i < n && text[i] != pat[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
}
