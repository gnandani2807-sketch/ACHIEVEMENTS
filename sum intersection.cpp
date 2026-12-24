#include <bits/stdc++.h>

using namespace std;

int main() {
    set < int > s1={2,3,5,6};
    set < int > s2={3,5,7,9};
    int n, x;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> x;
        s1.insert(x);
    }
    int m, y;
    cin >> m;
    for (int i = 1; i <= m; i++) {
        cin >> y;
        s2.insert(y);
    }
    set < int > s3;
    std::set_intersection(s1.begin(), s1.end(), s2.begin(), s2.end(), std::inserter(s3, s3.begin()));
    for (int v: s3) {
        cout << v << " ";
    }
    return 0;
}