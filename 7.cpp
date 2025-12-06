#include <bits/stdc++.h>
using namespace std;
struct Node {
    map<char, Node*> next;
};
void insertSuffix(Node* root, string s) {
    Node* cur = root;
    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (cur->next[c] == NULL) cur->next[c] = new Node;
        cur = cur->next[c];
    }
}
Node* buildSuffixTrie(string s) {
    Node* root = new Node;
    for (int i = 0; i < (int)s.size(); i++) insertSuffix(root, s.substr(i));
    return root;
}
bool searchPattern(Node* root, string p) {
    Node* cur = root;
    for (int i = 0; i < (int)p.size(); i++) {
        char c = p[i];
        if (cur->next[c] == NULL) return false;
        cur = cur->next[c];
    }return true;
}
int main() {
    string s, p;
    cout<<"enter string:";
    getline(cin, s);
    cout<<"enter suffix:";
    getline(cin, p);
    Node* root = buildSuffixTrie(s);
    if (searchPattern(root, p)) cout << "Found\n";
    else cout << "Not found\n";
    return 0;
}
