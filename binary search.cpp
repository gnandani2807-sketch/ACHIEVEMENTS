#include <bits/stdc++.h>

using namespace std;
int main() {
    int n,k=0;;
    cin >> n;
    int arr[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    int item, beg = 0, end = n - 1;
    cin >> item;
    while (beg <= end) 
    {
        int mid = (beg + end) / 2;
        if (arr[mid] == item) 
        {
            cout << "Item found at " << mid + 1;
           k++;
            break;
        }
        else
        {
        if (arr[mid] > item) 
        {
            end = mid - 1;
        }
        else {
            beg = mid + 1;
        }
        }
    }
    if(k==0)
    cout<<"item not found";
}