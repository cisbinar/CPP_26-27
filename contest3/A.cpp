#include <iostream>
#include <string>
#include <cstring>
#include <stack>

int main() {
    std::string s;
    std::cin >> s;

    std::stack<int> st;
    for (char c : s) {
        if (c == '(' or c == '{' or c == '[') {
            st.push(c);
        } else {
            if (st.empty()) {
                std::cout << "NO";
                return 0;
            }
            char elem = st.top();
            if ((c == '}' and elem == '{') or (c == ']' and elem == '[') or (c == ')' and elem == '(')) {
                st.pop();
            }
        }
    }
    if (st.empty()) {
        std::cout << "YES";
    } else {
        std::cout << "NO";
        }



    return 0;
}
