#include <bits/stdc++.h>

using namespace std;

int main() {

    int n, i, j;
    cin >> n;

    int arr[n];
    for (i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int k;
    cin >> k;

    int b[n];
    int c[k + 1];

    for (i = 0; i <= k; i++) {
        c[i] = 0;
    }

    for (j = 0; j < n; j++) {
        c[arr[j]] = c[arr[j]] + 1;
    }

    for (i = 1; i <= k; i++) {
        c[i] = c[i] + c[i - 1];
    }

    for (j = n - 1; j >= 0; j--) {
        b[c[arr[j]] - 1] = arr[j];
        c[arr[j]] = c[arr[j]] - 1;
    }

    for (i = 0; i < n; i++) {
        cout << b[i] << " ";
    }

    return 0;
}