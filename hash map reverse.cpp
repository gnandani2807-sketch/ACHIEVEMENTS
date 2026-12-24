#include <bits/stdc++.h>

using namespace std;

int main() {
  

    int a[5] = {
        1,
        3,
        5,
        9,
        10
    };
    
    map < int, int,greater<int> > m;
    for (int i: a)
    {
        m[i] += 1;

    }
    for (auto elem: m) {
        cout << elem.first << "-" << elem.second << endl;
    }
}