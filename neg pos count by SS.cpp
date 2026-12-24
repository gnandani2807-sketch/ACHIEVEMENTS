#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, i, count1 = 0, count2 = 0;
    cin >> n;

    int a[n];
    for (i = 0; i < n; i++) {
        cin >> a[i];
    }

    for (i = 0; i < n; i++) {
        if (a[i] < 0) {
            count1++;
        }
        else if (a[i] > 0) {
            count2++;
        }
    }

    cout << "negative count is " << count1 << endl;
    cout << "positive count is " << count2 << endl;

    return 0;
}