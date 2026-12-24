#include <bits/stdc++.h>
using namespace std;

int main() {
    string postfix;
    cout << "Enter postfix expression:\n";
    cin >> postfix;

    stack<int> st;
    for (char ch : postfix) {
        if (ch >= '0' && ch <= '9') {
            st.push(ch - '0');
        }
        else {
            int value2 = st.top();
            st.pop();

            int value1 = st.top();
            st.pop();

            if (ch== '+') {
                st.push(value1 + value2);
            }
            else if (ch=='-') {
                st.push(value1 - value2);
            }
            else if (ch== '*') {
                st.push(value1 * value2);
            }
            else if (ch== '/') {
                st.push(value1 / value2);
            }
        }
    }
    cout << "Result = " << st.top();
    return 0;
}