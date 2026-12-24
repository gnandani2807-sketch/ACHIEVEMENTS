#include <bits/stdc++.h>
using namespace std;

int main() {

    int x, n;
    cin >> n;

    set<int> s;

    for(int i = 1; i <= n; i++) {
        cin >> x;
        s.insert(x);
    }

    int sum = accumulate(s.begin(), s.end(), 0);

    cout << sum;

    return 0;
}}