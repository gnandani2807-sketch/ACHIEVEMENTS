#include <bits/stdc++.h>

using namespace std;

int main() {
    // map<int,string>m={{11,"nancy"},{12,"nency"},{13,"navya"}};

    // // m.insert(make_pair(12,"aa"));


    // m.erase(13);

    // for(auto elem:m){
    //     cout<<elem.first<<" ";
    //     cout<<elem.second<<endl;
    // }

    int a[5] = {
        1,
        3,
        7,
        9,
        10
    };
    map < int, int > m;
    for (int i: a)
    {
        m[i] += 1;

    }
    for (auto elem: m) {
        cout << elem.first << "-" << elem.second << endl;
    }
}