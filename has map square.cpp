#include <bits/stdc++.h>
using namespace std;

int main() {

    int a[5] = {1, 3, 7, 9, 10};

    map<int, int> m;

    // storing number and its square
    for(int i : a) {
        m[i] = i * i;
    }

    // printing
    for(auto elem : m) {
        cout << elem.first << " " << elem.second << endl;
    }

    return 0;
}